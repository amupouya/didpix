#include <didpix/apps/doctor/report.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::doctor {
TEST(Report, CountsSurviveWitnessLimits) {
    Report r({2, 1}, {}, {.output = 1});
    EXPECT_FALSE(r.clean());
    r.begin(Check::shapes, 3);
    for (data::Id i = 0; i < 3; i++) {
        r.add(Rule::outside, {data::Ref{{2, i}, 1}});
    }
    EXPECT_EQ(r.count(Severity::error), 3u);
    EXPECT_EQ(r.findings().size(), 1u);
    EXPECT_FALSE(r.complete());
    Report zero({2, 1}, {}, {.bytes = 0});
    zero.begin(Check::labels, 1);
    zero.add(Rule::unknown_class, {});
    EXPECT_EQ(zero.total(), 1u);
    EXPECT_TRUE(zero.findings().empty());
}

TEST(Report, PolicyAndStableGrouping) {
    Policy policy;
    policy.overrides[static_cast<std::size_t>(Rule::small)] = Severity::info;
    Report r({1, 1}, policy);
    r.begin(Check::shapes, 3);
    EXPECT_TRUE(r.clean());
    r.add(Rule::small, {data::Ref{{1, 1}, 1}});
    r.add(Rule::outside, {data::Ref{{1, 7}, 1}});
    r.add(Rule::outside, {data::Ref{{1, 2}, 1}});
    EXPECT_EQ(r.grouped(), (std::vector<std::size_t>{2, 1, 0}));
    EXPECT_EQ(r.count(Severity::info), 1u);
    EXPECT_THROW(r.add(Rule::outside, {data::Ref{{2, 1}, 1}}), std::invalid_argument);
}

TEST(Report, CancelledRunCannotPass) {
    std::stop_source stop;
    Report r({1, 1}, {}, {.stop = stop.get_token()});
    r.begin(Check::files, 0);
    stop.request_stop();
    EXPECT_FALSE(r.clean());
    EXPECT_THROW(r.begin(Check::labels, 0), data::Cancelled);
}
} // namespace didpix::apps::doctor
