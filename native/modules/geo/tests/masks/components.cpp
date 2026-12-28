#include <didpix/geo/masks.hpp>
#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <queue>
#include <random>

namespace {
using namespace didpix::geo;
using Pixels = std::vector<std::uint8_t>;

using Labels = std::vector<std::uint32_t>;
using Items = std::vector<MaskComponent>;
using enum Connectivity;

TEST(Components, DiagonalConnectivityAndRowWrap) {
    const Pixels data{1, 0, 0, 0, 1, 0, 0, 0, 1};
    const Mask m{{3, 3}, data};
    Labels labels(9, 77);
    EXPECT_EQ(components(m, four, labels),
              (Items{{1, {0, 0, 1, 1}}, {1, {1, 1, 2, 2}}, {1, {2, 2, 3, 3}}}));
    EXPECT_EQ(labels, (Labels{1, 0, 0, 0, 2, 0, 0, 0, 3}));
    EXPECT_EQ(components(m, eight, labels), (Items{{3, {0, 0, 3, 3}}}));
    EXPECT_EQ(labels, (Labels{1, 0, 0, 0, 1, 0, 0, 0, 1}));
    const Counts runs{3, 2, 3};
    EXPECT_EQ(components(RLE{{4, 2}, runs}, eight), (Items{{1, {3, 0, 4, 1}}, {1, {0, 1, 1, 2}}}));
}

TEST(Components, LateBridgeMergesEarlierLabelsAndPreservesHole) {
    const Pixels data{1, 0, 1, 0, 1, 1, 1, 1, 0, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1};
    Labels out(22, 99);
    EXPECT_EQ(components(Mask{{5, 4}, data}, four, std::span(out).subspan(1, 20)),
              (Items{{10, {0, 0, 3, 4}}, {1, {4, 0, 5, 1}}, {2, {4, 2, 5, 4}}}));
    EXPECT_EQ(out, (Labels{99, 1, 0, 1, 0, 2, 1, 1, 1, 0, 0, 1, 0, 1, 0, 3, 1, 1, 1, 0, 3, 99}));
}

TEST(Components, TallCompressedBlocksNeedNoLabelImage) {
    constexpr auto m = UINT32_MAX;
    constexpr auto n = std::uint64_t{m} * m;
    EXPECT_EQ(components(RLE{{m, m}, Counts{0, n}}, four),
              (Items{{n, {0, 0, double(m), double(m)}}}));
    EXPECT_EQ(components(RLE{{m, m}, Counts{1, n - 2, 1}}, eight),
              (Items{{n - 2, {0, 0, double(m), double(m)}}}));
    EXPECT_TRUE(components(RLE{{m, m}, Counts{n}}, four).empty());
    EXPECT_TRUE(components(Mask{{0, m}, {}}, four).empty());
}

TEST(Components, MalformedContractsFailBeforeLabelWrites) {
    Labels output(4, 42);
    EXPECT_THROW((void)components(RLE{{2, 2}, Counts{3}}, four, output), std::invalid_argument);
    EXPECT_THROW((void)components(Mask{{1, 1}, Pixels{1}}, eight, output), std::invalid_argument);
    EXPECT_THROW((void)components(RLE{{2, 2}, Counts{4}}, static_cast<Connectivity>(5), output),
                 std::invalid_argument);
    EXPECT_EQ(output, Labels(4, 42));
}

// Independent pixel flood fill, with no row-run or union-find logic.
Items flood(const Pixels &pixels, int width, Connectivity mode, Labels &labels) {
    const int height = static_cast<int>(pixels.size()) / width;
    Items items;
    for (int i = 0; i < width * height; ++i) {
        if (!pixels[i] || labels[i])
            continue;
        const auto id = static_cast<std::uint32_t>(items.size() + 1);
        std::queue<int> queue;
        labels[i] = id;
        queue.push(i);
        int x1 = width, y1 = height, x2 = 0, y2 = 0;
        std::uint64_t count = 0;
        while (!queue.empty()) {
            const int pos = queue.front();
            queue.pop();
            ++count;
            const int x = pos % width, y = pos / width;
            x1 = std::min(x1, x);
            y1 = std::min(y1, y);
            x2 = std::max(x2, x + 1);
            y2 = std::max(y2, y + 1);
            for (int dy = -1; dy <= 1; ++dy)
                for (int dx = -1; dx <= 1; ++dx) {
                    if (mode == four && dx && dy)
                        continue;
                    if (x + dx < 0 || x + dx >= width || y + dy < 0 || y + dy >= height)
                        continue;
                    const int next = (y + dy) * width + x + dx;
                    if (pixels[next] && !labels[next]) {
                        labels[next] = id;
                        queue.push(next);
                    }
                }
        }
        items.push_back({count, {double(x1), double(y1), double(x2), double(y2)}});
    }
    return items;
}

void check_flood(const Pixels &data, unsigned width) {
    const Mask dense{{width, static_cast<unsigned>(data.size() / width)}, data};
    const auto counts = encode(dense);
    for (auto mode : {four, eight}) {
        Labels expected(data.size()), actual(data.size(), 99);
        const auto want = flood(data, static_cast<int>(width), mode, expected);
        ASSERT_EQ(components(dense, mode, actual), want);
        ASSERT_EQ(actual, expected);
        std::fill(actual.begin(), actual.end(), 99);
        ASSERT_EQ(components(RLE{dense.size, counts}, mode, actual), want);
        ASSERT_EQ(actual, expected);
    }
}

TEST(Components, IndependentFloodFillAcrossSmallGridsAndRealisticTiles) {
    for (unsigned pattern = 0; pattern < 512; ++pattern) {
        Pixels data(9);
        for (unsigned i = 0; i < 9; ++i)
            data[i] = (pattern >> i) & 1u;
        check_flood(data, 3);
        check_flood(data, 1);
        check_flood(data, 9);
    }
    std::mt19937 gen(321);
    Pixels tile(257 * 193);
    for (unsigned density : {5, 50, 95}) {
        for (auto &p : tile)
            p = gen() % 100 < density;
        check_flood(tile, 257);
    }
}
} // namespace
