#include <didpix/mask/ops.hpp>
#include <gtest/gtest.h>
#include <random>

namespace {

using namespace didpix::mask;

TEST(Ops, SparseEndpointsAndOutputCap) {
    const Shape s{UINT32_MAX, 1000000};
    const Runs a(s, {{0, 1, 1, 8}, {0, 1, 10, 12}}), b(s, {{0, 1, 3, 10}, {0, 2, 20, 21}});
    EXPECT_EQ(combine(a, b, Op::unite, 2), (Runs(s, {{0, 1, 1, 12}, {0, 2, 20, 21}})));
    EXPECT_EQ(combine(a, b, Op::subtract, 2), (Runs(s, {{0, 1, 1, 3}, {0, 1, 10, 12}})));
    EXPECT_EQ(tally(a, b), (Counts{4, 5, 3}));
    EXPECT_THROW((void)combine(a, b, Op::exclusive, 2), std::length_error);
    EXPECT_THROW((void)invert(a, 3), std::length_error);
    EXPECT_TRUE(combine(a, a, Op::exclusive, 0) == Runs(s));
}

TEST(Ops, DenseAndSparseAgainstBooleanOracle) {
    std::mt19937 gen(33);
    const Shape s{23, 9, 5};
    std::vector<std::uint8_t> a(cells(s)), b(cells(s)), c(cells(s)), d(cells(s));
    for (auto &x : a) {
        x = gen() % 2;
    }
    for (auto &x : b) {
        x = gen() % 3 == 0;
    }
    auto u = dense(a, s), v = dense(b, s);
    auto left = encode(u, a.size()), right = encode(v, b.size());
    for (auto op : {Op::unite, Op::intersect, Op::subtract, Op::exclusive}) {
        combine(u, v, op, writable(c, s));
        decode(combine(left, right, op, a.size()), writable(d, s));
        for (std::size_t i = 0; i < c.size(); ++i) {
            bool expected = op == Op::unite       ? a[i] || b[i]
                            : op == Op::intersect ? a[i] && b[i]
                            : op == Op::subtract  ? a[i] && !b[i]
                                                  : a[i] != b[i];
            EXPECT_EQ(c[i], expected);
            EXPECT_EQ(d[i], expected);
        }
    }
    invert(u, writable(c, s));
    decode(invert(left, a.size()), writable(d, s));
    for (std::size_t i = 0; i < a.size(); ++i) {
        EXPECT_EQ(c[i], !a[i]);
        EXPECT_EQ(d[i], !a[i]);
    }
    EXPECT_EQ(tally(u, v), tally(left, right));
}

TEST(Ops, StridedAndInvalidOperands) {
    std::uint8_t a[]{1, 0, 1, 0}, b[]{1, 0, 1, 1}, out[]{8, 8, 8, 8, 8, 8};
    auto x = dense(a, {4, 1});
    Dense y(std::span{b}, {1, 1, 4}, {0, 0, -1}, 3);
    combine(x, y, Op::intersect, Writable(std::span{out}, {1, 1, 4}, {0, 0, -1}, 4));
    EXPECT_EQ(out[0], 8);
    EXPECT_EQ(out[1], 0);
    EXPECT_EQ(out[2], 0);
    EXPECT_EQ(out[3], 0);
    EXPECT_EQ(out[4], 1);
    EXPECT_EQ(out[5], 8);
    EXPECT_THROW(invert(x, writable(a, {4, 1})), std::invalid_argument);
    EXPECT_THROW((void)tally(x, dense(b, {2, 2})), std::invalid_argument);
    b[0] = 255;
    EXPECT_THROW((void)tally(x, y), std::invalid_argument);
    EXPECT_THROW((void)combine(Runs({2, 3}), Runs({2, 3}), static_cast<Op>(8), 2),
                 std::invalid_argument);
}

TEST(Ops, TallyNestedRunsWithSharedEndpointsAndDisjointPlanes) {
    const Shape shape{20, 2, 3};
    const Runs wide(shape, {{0, 0, 1, 17}, {1, 1, 4, 9}});
    const Runs pieces(shape, {{0, 0, 0, 1}, {0, 0, 3, 5}, {0, 0, 8, 17}, {2, 1, 4, 9}});
    EXPECT_EQ(tally(wide, pieces), (Counts{10, 11, 6}));
    EXPECT_EQ(tally(pieces, wide), (Counts{6, 11, 10}));
    EXPECT_EQ(tally(Runs(shape), wide), (Counts{0, 0, 21}));
    EXPECT_THROW((void)tally(wide, Runs({20, 2})), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)tally(wide, pieces, stop.get_token()), std::runtime_error);
}

} // namespace
