#include <didpix/apps/review/match.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::review {

TEST(Match, SameBoxDifferentClassReachesReview) {
    Box a{{1, 2}, 3, {0, 0, 4, 4}, .2}, b{{7, 2}, 5, {0, 0, 4, 4}};
    auto c = match({{1, 1}, 2}, {1, 1}, {&a, 1}, {2, 1}, {&b, 1});
    ASSERT_EQ(c.rows.size(), 1u);
    EXPECT_TRUE(c.rows[0].category);
    EXPECT_TRUE(c.rows[0].low_confidence);
    EXPECT_FALSE(c.rows[0].geometry);
    EXPECT_EQ(c.rows[0].overlap, 1);
}

TEST(Match, ExactClassFirstAndResidualGeometryUsesSharedBudget) {
    Box input[]{{{1, 1}, 2, {0, 0, 2, 2}}, {{2, 1}, 2, {10, 0, 12, 2}}};
    Box refs[]{{{3, 1}, 3, {0, 0, 2, 2}}, {{4, 1}, 2, {0, 0, 2, 2}}, {{5, 1}, 2, {10, 0, 11, 2}}};
    auto r = match({}, {1, 1}, input, {2, 1}, refs);
    ASSERT_EQ(r.rows.size(), 3u);
    EXPECT_FALSE(r.rows[0].disputed());
    EXPECT_EQ(r.rows[0].reference->object.id, 4u);
    EXPECT_TRUE(r.rows[1].geometry);
    EXPECT_EQ(r.rows[1].overlap, .5);
    EXPECT_FALSE(r.rows[2].observed);
    EXPECT_EQ(r.pairs, 6u);
    EXPECT_THROW((void)match({}, {1, 1}, input, {2, 1}, refs, {.pairs = 5}), std::length_error);
}

TEST(Match, UnpairedAndMalformedObjects) {
    Box a{{1, 1}, 3, {1, 1, 3, 3}};
    auto r = match({}, {1, 1}, {&a, 1}, {2, 1}, {});
    EXPECT_FALSE(r.rows.at(0).reference);
    a.bounds.x2 = 1;
    EXPECT_THROW((void)match({}, {1, 1}, {&a, 1}, {2, 1}, {}), std::invalid_argument);
}

TEST(Match, StableIdentitiesResolveTiesAndRejectDuplicateRevisions) {
    Box input[]{{{7, 1}, 2, {0, 0, 2, 2}}, {{3, 1}, 2, {0, 0, 2, 2}}};
    Box ref{{10, 1}, 2, {0, 0, 2, 2}};
    auto result = match({}, {1, 1}, input, {2, 1}, {&ref, 1});
    ASSERT_EQ(result.rows.size(), 2u);
    EXPECT_EQ(result.rows[0].observed->object.id, 3u);
    EXPECT_TRUE(result.rows[0].reference);
    EXPECT_FALSE(result.rows[1].reference);
    input[1].object = {7, 2};
    EXPECT_THROW((void)match({}, {1, 1}, input, {2, 1}, {&ref, 1}), std::invalid_argument);
}

TEST(Match, OneSidedResidualsKeepScoreOrderAndUseOneInputBuffer) {
    Box input[]{{{1, 1}, 2, {0, 0, 2, 2}, .2},
                {{2, 1}, 2, {0, 0, 2, 2}, .9},
                {{3, 1}, 2, {4, 4, 6, 6}, .8}};
    Box ref{{10, 1}, 2, {0, 0, 2, 2}};
    constexpr size_t budget =
        3 * sizeof(eval::Prediction) + sizeof(eval::Truth) + 3 * sizeof(Difference);
    auto r = match({}, {1, 1}, input, {2, 1}, {&ref, 1}, {}, {.bytes = budget});
    ASSERT_EQ(r.rows.size(), 3u);
    EXPECT_EQ(r.pairs, 3u);
    EXPECT_EQ(r.rows[0].observed->object.id, 2u);
    EXPECT_TRUE(r.rows[0].reference);
    EXPECT_EQ(r.rows[1].observed->object.id, 3u);
    EXPECT_EQ(r.rows[2].observed->object.id, 1u);
    EXPECT_TRUE(r.rows[2].low_confidence);
    EXPECT_THROW((void)match({}, {1, 1}, input, {2, 1}, {&ref, 1}, {}, {.bytes = budget - 1}),
                 std::length_error);
    auto missing = match({}, {1, 1}, {}, {2, 1}, input);
    ASSERT_EQ(missing.rows.size(), 3u);
    EXPECT_EQ(missing.rows[0].reference->object.id, 1u);
    EXPECT_EQ(missing.pairs, 0u);
}

TEST(Match, VerticalClassDisagreementsKeepIdentitiesAndSharedPairLimit) {
    constexpr size_t n = 256;
    std::vector<Box> left, right;
    for (size_t i = 0; i < n; ++i) {
        const double y = 16. * i;
        left.push_back({{i + 1, 1}, 1, {0, y, 10, y + 10}});
        right.push_back({{n - i, 2}, 2, {1, y, 11, y + 10}});
    }
    auto r = match({}, {1, 1}, left, {2, 1}, right, {.pairs = n * n});
    ASSERT_EQ(r.rows.size(), n);
    EXPECT_EQ(r.pairs, n * n);
    for (size_t i = 0; i < n; ++i) {
        ASSERT_TRUE(r.rows[i].reference);
        EXPECT_EQ(r.rows[i].reference->object.id, n - i);
        EXPECT_EQ(r.rows[i].overlap, 9. / 11);
        EXPECT_TRUE(r.rows[i].category);
    }
    EXPECT_THROW((void)match({}, {1, 1}, left, {2, 1}, right, {.pairs = n * n - 1}),
                 std::length_error);
}

TEST(Match, ProjectionCannotHideUnionOverflowOnDisjointBoxes) {
    std::vector<Box> a, b;
    for (unsigned i = 0; i < 32; ++i) {
        a.push_back({{i, 1}, 1, {-1e154, 0, 0, 1e154}});
        b.push_back({{i, 1}, 1, {1e154, 0, 2e154, 1e154}});
    }
    EXPECT_THROW((void)match({}, {1, 1}, a, {2, 1}, b), std::range_error);
}

} // namespace didpix::apps::review
