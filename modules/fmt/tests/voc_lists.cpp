#include <didpix/fmt/voc.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::voc {

namespace {

io::Reader source(std::string_view s) {
    return io::Reader(std::as_bytes(std::span(s)));
}

} // namespace

TEST(VocLists, ClassificationAndSplitEvidence) {
    auto rows = members(source("000001 +1\r\nb\t 0\nc -1"), true, {.chunk = 1});
    ASSERT_EQ(rows.size(), 3u);
    EXPECT_EQ(rows[0].stem, "000001");
    EXPECT_EQ(rows[0].label, Label::positive);
    EXPECT_EQ(rows[1].label, Label::ignore);
    EXPECT_EQ(rows[1].offset, 11u);
    EXPECT_EQ(rows[2].label, Label::negative);
    EXPECT_EQ(members(rows, true), "000001 1\nb 0\nc -1\n");
    EXPECT_THROW((void)members(rows), Invalid);
    for (auto text : {"a 3", "a", "a 1 1", "../b -1", "a -2"}) {
        EXPECT_THROW((void)members(source(text), true), Invalid);
    }
    try {
        (void)members(source("a\nb 2\n"));
        FAIL();
    } catch (const Invalid &e) {
        EXPECT_EQ(e.line, 2u);
        EXPECT_EQ(e.offset, 2u);
    }
    std::string text;
    for (int i = 0; i < 4097; ++i) {
        text += "train/" + std::to_string(i) + "\n";
    }
    auto batch = members(source(text), false, {.chunk = 7});
    EXPECT_EQ(batch.size(), 4097u);
    EXPECT_EQ(batch.back().stem, "train/4096");
    EXPECT_THROW((void)members(source(text), false, {.rows = 4096}), std::length_error);
}

TEST(VocLists, ResolveSidecarRootsAndAmbiguities) {
    Layout layout({{{1, 1}, "JPEGImages/a.jpg", 5},
                   {{2, 1}, "Annotations/a.xml", 4},
                   {{3, 1}, "SegmentationClass/a.png", 5},
                   {{4, 1}, "SegmentationObject/a.png", 8}});
    auto rows = members(source("a\n"));
    EXPECT_EQ(resolve(layout, rows, {Year::voc2007}).at(0).annotation, 1u);
    auto seg = resolve(layout, rows, {Year::voc2012, Task::segmentation});
    EXPECT_EQ(seg[0].image, 0u);
    EXPECT_EQ(seg[0].classes, 2u);
    EXPECT_EQ(seg[0].objects, 3u);
    EXPECT_THROW((void)resolve(layout, rows, {Year::voc2007, Task::segmentation}),
                 std::invalid_argument);
    Layout duplicate({{{1, 1}, "JPEGImages/a.jpg", 1}, {{2, 1}, "JPEGImages/a.jpg", 5}});
    EXPECT_THROW((void)resolve(duplicate, rows, {}), Invalid);
    EXPECT_THROW((void)resolve(layout, members(source("b")), {}), Invalid);
    EXPECT_EQ(
        resolve(layout, members(source("a -1"), true), {Year::voc2007, Task::classification})[0]
            .image,
        0u);
}

} // namespace didpix::fmt::voc
