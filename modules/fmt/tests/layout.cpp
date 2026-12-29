#include <didpix/fmt/layout.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt {

namespace {

constexpr std::string_view suffixes[]{".jpg", ".png"};
constexpr PairRule rule{"images", "labels", suffixes, ".txt"};

} // namespace

TEST(Layout, RelativeStemsAndPhysicalEvidence) {
    Layout layout({{{1, 1}, "images/train/a.jpg", 100},
                   {{2, 1}, "images/test/a.png", 2},
                   {{3, 1}, "labels\\train\\a.txt", 0},
                   {{4, 1}, "labels/b.txt", 2, State::unreadable},
                   {{5, 2}, "images/چ.png", 4}});
    auto result = layout.pair(rule);
    ASSERT_EQ(result.size(), 4u);
    using enum Association::Kind;
    EXPECT_EQ(result[0].kind, orphan);
    EXPECT_EQ(result[1].kind, missing);
    EXPECT_EQ(result[2].kind, paired);
    EXPECT_EQ(result[2].media, 0u);
    EXPECT_EQ(result[2].label, 2u);
    EXPECT_EQ(layout.entries()[2].state, State::empty);
    EXPECT_EQ(layout.find("labels/train/a.txt").front(), 2u);
    EXPECT_EQ(layout.entries()[2].path, "labels\\train\\a.txt");
    EXPECT_EQ(layout.find("images/چ.png").size(), 1u);
    EXPECT_EQ(layout.entries()[3].state, State::unreadable);
}

TEST(Layout, AmbiguityAndDestinationConflicts) {
    Layout layout({{{1, 1}, "images/A.jpg", 1},
                   {{2, 1}, "images/a.png", 2},
                   {{3, 1}, "labels/a.txt", 1},
                   {{4, 1}, "labels/A.txt", 1},
                   {{4, 1}, "labels/A.txt", 1},
                   {{7, 2}, "labels", 1},
                   {{9, 1}, "labels.other", 2}},
                  PathCase::ascii_fold);
    EXPECT_EQ(layout.find("LABELS/a.txt").size(), 3u);
    auto result = layout.pair(rule);
    ASSERT_EQ(result.size(), 5u);
    for (auto row : result) {
        EXPECT_EQ(row.kind, Association::Kind::ambiguous);
    }
    auto issues = layout.conflicts();
    for (auto kind :
         {Conflict::alias, Conflict::duplicate, Conflict::duplicate_key, Conflict::prefix}) {
        EXPECT_NE(std::ranges::find(issues, kind, &Collision::kind), issues.end());
    }
    Membership members[]{{0, "train"}, {0, "test"}, {0, "test"}};
    auto split = layout.splits(members);
    ASSERT_EQ(split.size(), 2u);
    EXPECT_EQ(split[0].kind, Conflict::repeated_member);
    EXPECT_EQ(split[1].kind, Conflict::overlap);
    EXPECT_THROW((void)layout.pair(rule, {.matches = 4}), std::length_error);
}

TEST(Layout, RejectEscapesAndBoundText) {
    for (auto path :
         {"", "/a", "a//b", "a/..", "a/./b", "a/../b", "x/", "C:\\a", "https://x", "\\\\host\\a"}) {
        EXPECT_THROW((void)relative_path(path), std::invalid_argument);
    }
    EXPECT_THROW((void)relative_path(std::string("a\0b", 3)), std::invalid_argument);
    EXPECT_THROW((void)Layout({{{1, 1}, "a.txt", 3}}, PathCase::exact, {.bytes = 9}),
                 std::length_error);
    Layout empty({});
    EXPECT_TRUE(empty.find("a").empty());
    EXPECT_TRUE(empty.pair(rule).empty());
}

TEST(Layout, EmbeddedRangeIsRelativeAndPinned) {
    std::array<std::byte, 8> bytes{};
    bytes[4] = std::byte{19};
    io::Reader input{std::span<const std::byte>(bytes)};
    input.seek(2);
    Entry source{{1, 4}, "stream.bin", 6};
    Embedded embed{{1, 4}, {2, 2}};
    auto sub = embed.open(source, input);
    EXPECT_EQ(sub.size(), 2u);
    EXPECT_EQ(sub.borrowed()->front(), std::byte{19});
    EXPECT_EQ(input.tell(), 2u);
    source.key.version++;
    EXPECT_THROW((void)embed.open(source, input), std::invalid_argument);
}

} // namespace didpix::fmt
