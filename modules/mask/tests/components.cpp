#include <didpix/mask/components.hpp>
#include <gtest/gtest.h>
#include <array>
#include <algorithm>
#include <queue>
#include <random>

namespace {

using namespace didpix::mask;
using enum Connectivity;
using Output = didpix::buf::View<std::uint32_t, 3>;

// Independent cell flood fill. No runs, union-find or production topology code.
std::vector<unsigned> reference(const std::vector<std::uint8_t> &v, Connectivity c) {
    std::vector<unsigned> ids(v.size());
    unsigned next = 0;
    for (int i = 0; i < 8 * 6 * 4; ++i) {
        if (!v[i] || ids[i]) {
            continue;
        }
        std::queue<int> q;
        q.push(i);
        ids[i] = ++next;
        while (!q.empty()) {
            int pos = q.front();
            q.pop();
            for (int dz = -1; dz <= 1; ++dz) {
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        if ((c == four || c == eight) && dz) {
                            continue;
                        }
                        int distance = std::abs(dx) + std::abs(dy) + std::abs(dz);
                        if (distance > (c == six || c == four ? 1 : c == eighteen ? 2 : 3)) {
                            continue;
                        }
                        int x = pos % 8 + dx, y = pos / 8 % 6 + dy, z = pos / 48 + dz;
                        if (x < 0 || x >= 8 || y < 0 || y >= 6 || z < 0 || z >= 4) {
                            continue;
                        }
                        int j = z * 48 + y * 8 + x;
                        if (v[j] && !ids[j]) {
                            ids[j] = next;
                            q.push(j);
                        }
                    }
                }
            }
        }
    }
    return ids;
}

TEST(Components, IndependentCellOracleAcrossSeams) {
    std::mt19937 gen(861);
    for (int seed = 0; seed < 18; ++seed) {
        std::vector<std::uint8_t> v(192);
        for (auto &p : v) {
            p = gen() % 8 < 1 + unsigned(seed) % 6;
        }
        auto input = dense(v, {8, 6, 4});
        auto tiled = partition(encode(input, 192), {3, 4, 2}, {12, 192});
        for (auto c : {four, eight, six, eighteen, twenty_six}) {
            const auto expected = reference(v, c);
            auto first = label(input, c, {192, 192});
            auto second = label(tiled, c, {192, 192}, 12);
            std::vector<std::uint32_t> out(192, 888);
            first.write(Output(std::span{out}, {4, 6, 8}));
            EXPECT_EQ(out, expected);
            for (unsigned i = 0; i < 192; ++i) {
                EXPECT_EQ(second.at({i % 8, i / 8 % 6, i / 48}), expected[i]);
            }
            ASSERT_EQ(first.groups().size(), second.groups().size());
            for (unsigned i = 0; i < first.groups().size(); ++i) {
                EXPECT_EQ(first.groups()[i].count, static_cast<std::uint64_t>(std::count(
                                                       expected.begin(), expected.end(), i + 1)));
                EXPECT_EQ(first.groups()[i], second.groups()[i]);
            }
        }
    }
}

TEST(Components, LaterBridgeAndFirstEncounterIds) {
    const Shape s{8, 3};
    Runs r(s, {{0, 0, 0, 1}, {0, 0, 3, 5}, {0, 0, 7, 8}, {0, 1, 0, 4}});
    Labels l(r, four, {4, 2});
    EXPECT_EQ(l.at({3, 0}), 1u);
    EXPECT_EQ(l.at({7, 0}), 2u);
    EXPECT_EQ(l.at({2, 0}), 0u);
    ASSERT_EQ(l.groups().size(), 2u);
    EXPECT_EQ(l.groups()[0].count, 7u);
    EXPECT_EQ(l.groups()[0].bounds, rect(0, 0, 5, 2));
    EXPECT_EQ(l.select(2, 1), (Runs(s, {{0, 0, 7, 8}})));
    EXPECT_THROW((void)l.select(1, 2), std::length_error);
    EXPECT_THROW((void)l.select(0, 2), std::out_of_range);
    EXPECT_THROW((void)Labels(r, four, {4, 1}), std::length_error);
    EXPECT_THROW((void)Labels(r, four, {3, 2}), std::length_error);
    EXPECT_THROW((void)Labels(r, static_cast<Connectivity>(5), {4, 2}), std::invalid_argument);
}

TEST(Components, CheckerboardBudgetAndConnectivity) {
    std::vector<std::uint8_t> bytes(4096 * 4096);
    for (unsigned i = 0; i < bytes.size(); ++i) {
        bytes[i] = (i + i / 4096) % 2;
    }
    EXPECT_THROW((void)label(dense(bytes, {4096, 4096}), four, {100, 100}), std::length_error);
    auto src = dense(bytes, {4096, 8});
    auto planar = label(src, four, {16384, 16384}), diagonal = label(src, eight, {16384, 1});
    EXPECT_EQ(planar.groups().size(), 16384u);
    ASSERT_EQ(diagonal.groups().size(), 1u);
    EXPECT_EQ(diagonal.groups()[0].count, 16384u);
}

TEST(Components, ExtremeSparseAndStridedExpansion) {
    const Shape s{UINT32_MAX, UINT32_MAX};
    Labels sparse(Runs(s, {{0, 0, 1, 2}, {0, UINT32_MAX - 1, 2, 3}}), eight, {2, 2});
    EXPECT_EQ(sparse.at({2, UINT32_MAX - 1}), 2u);
    Labels labels(Runs({3, 1}, {{0, 0, 0, 1}, {0, 0, 2, 3}}), four, {2, 2});
    std::array<std::uint32_t, 5> pixels{7, 7, 7, 7, 7};
    labels.write(Output(std::span{pixels}, {1, 1, 3}, {0, 0, -1}, 3));
    EXPECT_EQ(pixels, (std::array<std::uint32_t, 5>{7, 2, 0, 1, 7}));
    EXPECT_THROW(labels.write(Output(std::span{pixels}, {1, 1, 2})), std::invalid_argument);
    auto empty = label(dense({}, {0, 5}), four, {0, 0});
    EXPECT_TRUE(empty.groups().empty());
}

} // namespace
