#include <didpix/apps/debugger/filter.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Filter, DistinguishIntentionalDropFromUnexpectedDropAtInclusiveThreshold) {
    ann::Schema schema(1, {{2, "car"}});
    ann::Policy policy(4, schema, {{2, ann::Action::drop, .7}});
    Observation row{{3}, {{{9, 1}, 6}, pipe::Change::dropped, .6, 4}, true, false};
    EXPECT_EQ(diagnose(row, {6, 2}, 1, policy).finding, Finding::expected);
    row.record.visibility = .7;
    EXPECT_EQ(diagnose(row, {6, 2}, 1, policy).finding, Finding::suspect);
    EXPECT_EQ(diagnose(row, {6, 2}, 3, policy).finding, Finding::unknown);
    EXPECT_THROW((void)diagnose(row, {6, 2, .8}, 1, policy), std::invalid_argument);
    row.uncertain = true;
    EXPECT_EQ(diagnose(row, {6, 2}, 1, policy).finding, Finding::unknown);
}

TEST(Filter, ReevaluateOneCropUnderTwoRules) {
    ann::Schema schema(1, {{2, "car"}});
    ann::Attachment shape{7, {9, 1}, 2, {5}, geo::XYXY{24, 0, 34, 10}};
    pipe::Label label{{5, 3}, shape, 2};
    auto measured = pipe::labels({&label, 1}, pipe::crop_map({100, 10}, {30, 10}, 0, 0));
    auto decision = [&](Id version, double threshold) {
        return reconsider(measured, 1,
                          ann::Policy(version, schema, {{2, ann::Action::drop, threshold}}))
            .front()
            .decision.action;
    };
    EXPECT_EQ(decision(7, .7), ann::Action::drop);
    EXPECT_EQ(decision(8, .4), ann::Action::keep);
    EXPECT_EQ(measured.front().evidence.visibility, .6);
}

} // namespace didpix::apps::debugger
