#include <didpix/apps/cleaner/keep.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::cleaner {

namespace {

constexpr data::Ref a{{1, 1}, 2}, b{{1, 2}, 1};
constexpr Comparison equal{{a, b, 0}, Match::exact, std::numeric_limits<double>::infinity()};

} // namespace

TEST(Keep, SoleReviewOverridesSharpness) {
    data::Focus object{3, {4, 5}};
    Copy copies[]{{a, 90, {}, true}, {b, 20, {&object, 1}, true}};
    auto plan = keep(copies, {&equal, 1});
    EXPECT_EQ(plan.sharpest, a);
    EXPECT_EQ(plan.representative, b);
    ASSERT_EQ(plan.missing.size(), 1u);
    EXPECT_EQ(plan.missing.front().source, b);
    EXPECT_EQ(plan.missing.front().object, object);
    data::Focus another{4, {4, 5}};
    copies[0].reviewed = {&another, 1};
    EXPECT_FALSE(keep(copies, {&equal, 1}).representative);
}

TEST(Keep, IncompleteAndNearOnlyAreReviewOnly) {
    Copy copies[]{{b, 20, {}, true}, {a, 20, {}, true}};
    EXPECT_EQ(keep(copies, {&equal, 1}).representative, a);
    Comparison near{{a, b, 1}, Match::near, 42};
    EXPECT_FALSE(keep(copies, {&near, 1}).representative);
    copies[1].complete = false;
    EXPECT_FALSE(keep(copies, {&equal, 1}).representative);
    EXPECT_THROW((void)keep(copies, {}), std::invalid_argument);
}

TEST(Keep, RejectContradictoryOrUnmeasuredCopies) {
    Copy copies[]{{b, 20, {}, true}, {a, 20, {}, true}};
    Comparison conflict[]{equal, {{b, a, 0}, Match::different, 2}};
    EXPECT_THROW((void)keep(copies, conflict), std::invalid_argument);
    auto unsupported = equal;
    unsupported.psnr = 30;
    EXPECT_THROW((void)keep(copies, {&unsupported, 1}), std::invalid_argument);
}

} // namespace didpix::apps::cleaner
