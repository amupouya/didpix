#include <algorithm>
#include <didpix/mask/runs.hpp>
#include <gtest/gtest.h>
#include <array>
#include <random>

namespace {

using namespace didpix::mask;
using Span = didpix::mask::Run;

TEST(Runs, RejectInvalidOrderBoundsAndNeighbors) {
    const Shape s{6, 3, 2};
    for (auto r : {Span{0, 0, 2, 2}, Span{0, 0, 1, 7}, Span{0, 3, 0, 1}, Span{2, 0, 1, 2}}) {
        EXPECT_THROW((void)Runs(s, {r}), std::invalid_argument);
    }
    for (auto r : {Span{0, 0, 0, 1}, Span{0, 1, 2, 4}, Span{0, 1, 3, 5}}) {
        EXPECT_THROW((void)Runs(s, {{0, 1, 1, 3}, r}), std::invalid_argument);
    }
    EXPECT_THROW((void)Runs(s).occupied({6, 0}), std::out_of_range);
}

TEST(Runs, BoundedBuilderAndLookup) {
    Builder b({9, 2}, 1);
    b.append({0, 0, 1, 3});
    b.append({0, 0, 3, 6});
    EXPECT_THROW(b.append({0, 0, 7, 8}), std::length_error);
    auto r = std::move(b).finish();
    EXPECT_EQ(r.spans().size(), 1u);
    EXPECT_TRUE(r.occupied({5, 0}));
    EXPECT_FALSE(r.occupied({6, 0}));
    EXPECT_FALSE(r.occupied({1, 1}));
}

TEST(Runs, OwnedSnapshotScanOrderAndDecode) {
    std::uint8_t b[]{1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 0};
    auto input = dense(b, {3, 2, 2});
    EXPECT_THROW((void)encode(input, 2), std::length_error);
    auto r = encode(input, 4);
    b[0] = 0;
    EXPECT_EQ(r, (Runs({3, 2, 2}, {{0, 0, 0, 2}, {0, 1, 0, 1}, {1, 0, 0, 2}})));
    std::array<std::uint8_t, 6> out{7, 7, 7, 7, 7, 7};
    read(r, {{1, 0, 0}, {3, 1, 2}}, Writable(std::span{out}, {2, 1, 2}, {3, 0, -1}, 1));
    EXPECT_EQ(out, (std::array<std::uint8_t, 6>{0, 1, 7, 0, 1, 7}));
    EXPECT_THROW(decode(r, writable(out, {3, 2})), std::invalid_argument);
}

TEST(Runs, WindowSkipsEmptyPlanesAndSuffixes) {
    const Shape s{10000, 5000, 100000};
    Runs r(s, {{0, 0, 0, 1},
               {0, 3, 10, 20},
               {0, 3, 30, 40},
               {1, 0, 0, 9},
               {1, 4, 0, 8},
               {1, 4, 14, 24},
               {99999, 0, 1, 2}});
    std::vector<Span> spans;
    scan(r, {{12, 3, 0}, {17, 5, 99999}}, [&](Span v) { spans.push_back(v); });
    EXPECT_EQ(spans, (std::vector<Span>{{0, 3, 12, 17}, {1, 4, 14, 17}}));
}

TEST(Runs, RandomCropsMatchDirectVoxelIndexing) {
    std::mt19937 gen(49);
    std::vector<std::uint8_t> source(17 * 13 * 6);
    for (auto &v : source) {
        v = gen() % 2;
    }
    const auto r = encode(dense(source, {17, 13, 6}), source.size());
    for (unsigned z = 0; z < 5; ++z) {
        for (unsigned y = 0; y < 10; ++y) {
            for (unsigned x = 0; x < 13; ++x) {
                std::uint8_t out[24];
                read(r, {{x, y, z}, {x + 4, y + 3, z + 2}}, writable(out, {4, 3, 2}));
                for (unsigned i = 0; i < 24; ++i) {
                    EXPECT_EQ(out[i],
                              source[((z + i / 12) * 13 + y + (i / 4) % 3) * 17 + x + i % 4]);
                }
            }
        }
    }
}

} // namespace

TEST(Runs, ReverseDecodeCrossesChunkBoundary) {
    using namespace didpix::mask;
    std::vector<std::uint8_t> bytes(70001, 9);
    const Runs source({70001, 1}, {{0, 0, 1, 70001}});
    decode(source, Writable(std::span{bytes}, {1, 1, 70001}, {0, 0, -1}, 70000));
    EXPECT_EQ(bytes.back(), 0);
    EXPECT_EQ(std::count(bytes.begin(), bytes.end(), 1), 70000);
}
