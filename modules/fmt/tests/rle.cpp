#include <didpix/fmt/rle.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::rle {

TEST(Rle, ColumnMajorAndOffsetRowMajorDiffer) {
    mask::Shape shape{3, 2};
    Counts columns{0, 2, 1, 2, 1};
    mask::Runs expected(shape, {{0, 0, 0, 1}, {0, 0, 2, 3}, {0, 1, 0, 2}});
    EXPECT_EQ(coco(shape, columns), expected);
    EXPECT_EQ(coco(expected), columns);
    EXPECT_EQ(pack(columns, shape), "02100");
    EXPECT_EQ(inspect("02100", shape).foreground, 4u);
    EXPECT_EQ(coco(shape, "02100", {.bytes = 5}), expected);
    Counts rows{0, 1, 1, 3, 1};
    auto crop = mask::rect(10, 4, 13, 6);
    mask::Runs moved({20, 10}, {{0, 4, 10, 11}, {0, 4, 12, 13}, {0, 5, 10, 12}});
    EXPECT_EQ(cvat(moved, crop), rows);
    EXPECT_EQ(cvat({20, 10}, crop, rows), moved);
    EXPECT_THROW((void)cvat(moved, mask::rect(11, 4, 13, 6)), std::invalid_argument);
}

TEST(Rle, ReferenceVectorsAndSparseHoles) {
    // Independently encoded with pycocotools 2.0.11 from the literal rows.
    struct Example {
        std::vector<std::string> rows;
        std::string text;
    };

    for (auto &ex : std::vector<Example>{
             {{"11111", "10001", "10001", "11111"}, "052M0003"},
             {{"1010", "0101", "1010"}, "0110000000000"},
             {{"00000000001", "01000111110", "11110000000"}, "21111O0020N0000000O01"},
             {{"110000", "000010", "000100", "000100", "100001"}, "013180GO50"},
             {{"01101000000000101110"}, "121O80H20"}}) {
        mask::Shape shape{uint32_t(ex.rows[0].size()), uint32_t(ex.rows.size())};
        auto result = coco(shape, ex.text);
        for (uint32_t y = 0; y < shape.height; ++y) {
            for (uint32_t x = 0; x < shape.width; ++x) {
                EXPECT_EQ(result.occupied({x, y}), ex.rows[y][x] == '1');
            }
        }
        EXPECT_EQ(pack(coco(result), shape), ex.text);
    }
}

TEST(Rle, ExhaustiveSmallPlanesAgainstIndependentPixelScan) {
    mask::Shape shape{4, 3};
    for (unsigned pixels = 0; pixels < (1u << 12); ++pixels) {
        Counts counts{0};
        for (unsigned x = 0; x < 4; ++x) {
            for (unsigned y = 0; y < 3; ++y) {
                unsigned bit = (pixels >> (4 * y + x)) & 1;
                if ((counts.size() - 1) % 2 != bit) {
                    counts.push_back(0);
                }
                counts.back()++;
            }
        }
        auto runs = coco(shape, counts);
        for (unsigned i = 0; i < 12; ++i) {
            ASSERT_EQ(runs.occupied({i % 4, i / 4}), bool(pixels & (1u << i)));
        }
        ASSERT_EQ(coco(runs), counts);
    }
}

TEST(Rle, UniformSpansDoNotNeedDenseWorkspace) {
    mask::Shape s{UINT32_MAX, 1};
    Counts full{0, UINT32_MAX};
    auto runs = coco(s, full, {.runs = 1, .events = 2, .active = 2, .lines = 1});
    EXPECT_EQ(runs.spans().size(), 1u);
    EXPECT_EQ(coco(runs, {.lines = 0}), full);
    EXPECT_EQ(unpack(pack(full, s), s), full);
    EXPECT_EQ(inspect(Counts{uint64_t(UINT32_MAX) * 2}, {UINT32_MAX, 2}).foreground, 0u);
    EXPECT_THROW((void)pack(Counts{uint64_t(UINT32_MAX) * 2}, {UINT32_MAX, 2}), std::range_error);
    EXPECT_THROW((void)coco(s, full, {.events = 1}), std::length_error);
    EXPECT_THROW((void)coco(s, full, {.active = 1}), std::length_error);
    EXPECT_THROW((void)coco(s, full, {.runs = 0}), std::length_error);
}

TEST(Rle, MalformedLengthsAndCancellation) {
    for (auto text : {"", "P", "/", "p", "O", "P0", "ooooooo0", "02", "0101", "0210O"}) {
        EXPECT_THROW((void)inspect(text, {3, 2}), std::invalid_argument) << text;
    }
    EXPECT_THROW((void)inspect(Counts{1, UINT64_MAX}, {3, 2}), std::invalid_argument);
    EXPECT_THROW((void)inspect("0", {0, 1}), std::invalid_argument);
    EXPECT_THROW((void)unpack("02100", {3, 2}, {.counts = 4}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)coco({3, 2}, "02100", {.stop = stop.get_token()}), std::runtime_error);
}

} // namespace didpix::fmt::rle
