#include <didpix/mask/regions.hpp>
#include <gtest/gtest.h>
#include <random>

namespace {

using namespace didpix::mask;
using Span = didpix::mask::Run;

TEST(Regions, CropMergesTileSeamsBeforeChargingOutput) {
    const Runs r({10, 3}, {{0, 1, 1, 10}});
    const auto t = partition(r, {3, 2}, {4, 4});
    auto window = rect(2, 1, 9, 3);
    auto snapshot = extract(t, window, {3, 1});
    EXPECT_EQ(snapshot, (Runs({7, 2}, {{0, 0, 0, 7}})));
    EXPECT_EQ(extract(r, window, 1), snapshot);
    EXPECT_THROW((void)extract(t, window, {2, 1}), std::length_error);
    EXPECT_THROW((void)extract(t, window, {3, 0}), std::length_error);
}

TEST(Regions, HoleAndDisconnectedRowsRemainSeparate) {
    Runs r({8, 4},
           {{0, 0, 0, 8}, {0, 1, 0, 2}, {0, 1, 6, 8}, {0, 2, 0, 2}, {0, 2, 6, 8}, {0, 3, 0, 8}});
    auto tiles = partition(r, {2, 2}, {8, 16});
    std::vector<Span> all;
    std::vector<std::size_t> lengths;
    Span scratch[4];
    auto sink = [&](std::span<const Span> s) {
        lengths.push_back(s.size());
        all.insert(all.end(), s.begin(), s.end());
    };
    chunks(tiles, full(r.shape()), 8, scratch, sink);
    EXPECT_EQ(all, (std::vector<Span>(r.spans().begin(), r.spans().end())));
    EXPECT_EQ(lengths, (std::vector<std::size_t>{4, 2}));
    EXPECT_THROW(chunks(r, full(r.shape()), {}, sink), std::invalid_argument);
    auto snapshot = extract(tiles, full(r.shape()), {8, 6});
    tiles.replace({{{0, 0}, Runs({2, 2})}});
    EXPECT_EQ(snapshot, r);
    EXPECT_FALSE(tiles.occupied({0, 0}));
}

TEST(Regions, RandomThreeDimensionalWindowsMatchOriginalCells) {
    const Shape shape{21, 15, 7};
    std::mt19937 gen(913);
    std::vector<std::uint8_t> voxels(cells(shape));
    for (auto &x : voxels) {
        x = gen() % 5 == 0;
    }
    auto d = dense(voxels, shape);
    auto t = partition(encode(d, voxels.size()), {5, 4, 3}, {60, voxels.size()});
    for (unsigned z = 0; z < 5; ++z) {
        for (unsigned y = 0; y < 10; ++y) {
            for (unsigned x = 0; x < 12; x += 2) {
                Window w{{x, y, z}, {x + 10, y + 6, z + 3}};
                std::uint8_t out[180];
                read(t, w, writable(out, {10, 6, 3}), 60);
                for (unsigned i = 0; i < 180; ++i) {
                    EXPECT_EQ(out[i],
                              voxels[((z + i / 60) * 15 + y + i / 10 % 6) * 21 + x + i % 10]);
                }
                EXPECT_EQ(extract(t, w, {60, 180}), extract(d, w, 180));
            }
        }
    }
}

TEST(Regions, CancellationIsNotEndOfStream) {
    std::uint8_t bytes[]{1, 0, 1, 0, 1};
    Span scratch[1];
    std::stop_source stop;
    unsigned calls = 0;
    EXPECT_THROW(chunks(
                     dense(bytes, {5, 1}), rect(0, 0, 5, 1), scratch,
                     [&](auto) {
                         ++calls;
                         stop.request_stop();
                     },
                     stop.get_token()),
                 std::runtime_error);
    EXPECT_EQ(calls, 1u);
    auto empty = extract(Tiles({0, 4}, {3, 2}), rect(0, 0, 0, 4), {0, 0});
    EXPECT_TRUE(empty.spans().empty());
}

TEST(Regions, UnevenTileHeadsKeepSparseRowsAndSeamsInOrder) {
    const Shape shape{31, 21};
    std::mt19937 gen(781);
    std::vector<std::uint8_t> pixels(cells(shape));
    for (unsigned round = 0; round < 24; ++round) {
        for (auto &x : pixels) {
            x = gen() % 11 <= round % 10;
        }
        auto src = dense(pixels, shape);
        auto tiles = partition(encode(src, pixels.size()), {1 + round % 7, 1 + round % 9},
                               {pixels.size(), pixels.size()});
        const auto w = rect(round % 5, 1, 30, 19);
        const auto actual = extract(tiles, w, {tiles.size(), pixels.size()});
        for (unsigned y = 1; y < 19; ++y) {
            for (unsigned x = w.begin.x; x < 30; ++x) {
                ASSERT_EQ(actual.occupied({x - w.begin.x, y - 1}), bool(pixels[y * 31 + x]));
            }
        }
    }
}

} // namespace
