#include <didpix/apps/doctor/files.hpp>
#include <didpix/media/image.hpp>
#include <didpix/media/tiff.hpp>
#include <algorithm>
#include <gtest/gtest.h>
#include <system_error>

namespace didpix::apps::doctor {

TEST(Files, TruncatedMiddleResourceDoesNotHideLaterProblems) {
    media::Image image{{2, 1, img::Format::gray, img::DType::u8}, {img::DType::u8, {1, 2}, 2}};
    auto png = media::encode_image(image.view());
    Asset rows[]{{{{1, 1}, 2}, 0},
                 {{{1, 2}, 2}, 0},
                 {{{1, 3}, 2}, 0, media::Format::jpeg},
                 {{{1, 4}, 2}, 0},
                 {{{1, 5}, 2}, 0}};
    Report r({1, 1});
    auto open = [&](std::size_t i) -> media::OpenFrame::result_type {
        if (i == 3) {
            return {};
        }
        if (i == 4) {
            throw std::system_error(std::make_error_code(std::errc::permission_denied));
        }
        auto bytes = std::span<const std::byte>(png);
        return media::OpenFrame::result_type(std::in_place, i == 1 ? bytes.first(24) : bytes);
    };
    files(r, rows, open);
    auto f = r.findings();
    ASSERT_EQ(f.size(), 4u);
    EXPECT_EQ(f[0].rule, Rule::corrupt);
    EXPECT_EQ(f[0].where.sample->key.id, 2u);
    EXPECT_EQ(f[1].rule, Rule::wrong_format);
    EXPECT_EQ(f[2].rule, Rule::missing_media);
    EXPECT_EQ(f[3].rule, Rule::unreadable);
    EXPECT_THROW(files(r, rows, open, {.decoded = 1}), std::length_error);
}

TEST(Files, SidecarsKeepUnboundOrphansAndEmptyLabelsSeparate) {
    fmt::Layout layout({{{10, 1}, "images/a.jpg", 5},
                        {{11, 1}, "images/b.jpg", 5},
                        {{12, 1}, "labels/a.txt", 0},
                        {{13, 1}, "labels/c.txt", 4}});
    std::optional<data::Ref> refs[]{data::Ref{{1, 7}, 1}, data::Ref{{1, 9}, 1}, {}, {}};
    constexpr std::string_view suffix[]{".jpg"};
    Report r({1, 1});
    sidecars(r, layout, {"images", "labels", suffix, ".txt"}, refs);
    ASSERT_EQ(r.total(), 2u);
    EXPECT_EQ(r.findings()[0].rule, Rule::missing_label);
    EXPECT_EQ(r.findings()[0].where.sample->key.id, 9u);
    EXPECT_EQ(r.findings()[1].rule, Rule::orphan);
    EXPECT_FALSE(r.findings()[1].where.sample);
}

TEST(Files, RequireTheDeclaredTaskAndPositiveEvidence) {
    Report r({1, 1});
    fmt::ProfileKey key{"lab", "1", "rows", "image", "pose"};
    auto box = key;
    box.task = "box";
    format(r, {}, key, {fmt::Resolution::unique, {{box, true, true}}});
    format(r, {}, key, {fmt::Resolution::insufficient, {}});
    EXPECT_EQ(r.count(Severity::error), 1u);
    EXPECT_FALSE(r.complete());
}

TEST(Files, LargeTiffFitsAWindowBudgetAndLeavesInputUntouched) {
    constexpr unsigned width = 513, height = 385;
    media::Image image{{width, height, img::Format::gray, img::DType::u8},
                       {img::DType::u8, {height, width}, width * height}};
    std::ranges::fill(image.pixels.write().flat(), std::byte{17});
    auto view = image.view();
    auto encoded = media::encode_tiff({&view, 1}, 32);
    const auto before = encoded;
    Asset asset{{{1, 5}, 1}, 0, media::Format::tiff, data::Extent{width, height}};
    Report r({1, 1});
    files(r, {&asset, 1},
          [&](std::size_t) {
              return media::OpenFrame::result_type(std::in_place,
                                                   std::span<const std::byte>(encoded));
          },
          {.decoded = 65536});
    EXPECT_TRUE(r.clean());
    EXPECT_EQ(before, encoded);
}

TEST(Files, MatchedSidecarsRetainSpecificFailureReasons) {
    using S = fmt::State;
    const std::pair<S, Rule> expected[]{{S::malformed, Rule::invalid_label},
                                        {S::unsupported, Rule::unsupported},
                                        {S::unreadable, Rule::unreadable},
                                        {S::unlabelled, Rule::unverified}};
    for (auto [state, rule] : expected) {
        fmt::Layout layout({{{10, 1}, "images/a.jpg", 5}, {{11, 1}, "labels/a.txt", 1, state}});
        std::optional<data::Ref> refs[]{data::Ref{{1, 7}, 1}, {}};
        constexpr std::string_view suffix[]{".jpg"};
        Report r({1, 1});
        sidecars(r, layout, {"images", "labels", suffix, ".txt"}, refs);
        ASSERT_EQ(r.total(), 1u);
        EXPECT_EQ(r.findings()[0].rule, rule);
        EXPECT_EQ(r.findings()[0].where.detail, 11u);
        EXPECT_EQ(r.findings()[0].where.sample->key.id, 7u);
    }
}
} // namespace didpix::apps::doctor
