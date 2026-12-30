#include <didpix/apps/playground/labels.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Labels, CroppedObjectsStayLostAfterPadding) {
    std::array<std::byte, 32> b{};
    img::View image({b, img::DType::u8, tensor::Layout({4, 8})}, img::Format::gray);
    Recipe recipe({1, 1}, {{9, Warp{pipe::Crop{2, 0}, 4, 4}}, {8, Warp{pipe::Pad{2, 0}, 8, 4}}});
    auto r = run(Plan(recipe, describe(image)), {{{1, 5}, 2}, image});
    ann::Attachment a{1, {1, 2}, 1, {5}, geo::XYXY{0, 0, 4, 4}},
        beyond{2, {2, 2}, 1, {5}, geo::XYXY{6, 0, 8, 2}};
    pipe::Label input[]{{{5, 2}, a, 1}, {{5, 2}, beyond, 1}};
    auto out = labels(r, input);
    ASSERT_EQ(out.rows.size(), 2u);
    EXPECT_EQ(out.changes[0].visibility, .5);
    EXPECT_EQ(out.changes.size(), 3u);
    EXPECT_TRUE(out.changes[1].lost);
    EXPECT_FALSE(out.rows[1].geometry);
    EXPECT_EQ(std::get<geo::XYXY>(*out.rows[0].geometry), (geo::XYXY{2, 0, 4, 4}));
    EXPECT_EQ(std::get<geo::XYXY>(a.geometry).x1, 0);
}

TEST(Labels, RefuseStaleAttachmentsEvenOnIdentity) {
    std::array<std::byte, 4> b{};
    img::View image({b, img::DType::u8, tensor::Layout({2, 2})}, img::Format::gray);
    auto r = run(Plan(Recipe({}), describe(image)), {{{1, 5}, 2}, image});
    ann::Attachment a{1, {1, 2}, 1, {5}, geo::XYXY{0, 0, 1, 1}};
    pipe::Label row{{5, 1}, a, 7};
    EXPECT_THROW((void)labels(r, {&row, 1}), std::invalid_argument);
    row.origin.revision = 2;
    EXPECT_EQ(labels(r, {&row, 1}).rows[0].evidence.witness.category, 7u);
}

TEST(Labels, CancelBeforeCopyingUnchangedShapes) {
    std::array<std::byte, 1> b{};
    img::View v({b, img::DType::u8, tensor::Layout({1, 1})}, img::Format::gray);
    auto r = run(Plan(Recipe({}), describe(v)), {{}, v});
    std::stop_source s;
    s.request_stop();
    EXPECT_THROW((void)labels(r, {}, nullptr, {.stop = s.get_token()}), data::Cancelled);
}

} // namespace didpix::apps::playground
