#include <didpix/apps/converter/mapping.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::converter {

TEST(ConverterMapping, SparseClassesAndZeroIdsAreReversible) {
    Mapping map({1, 3}, {91, 0});
    Label labels[] = {{{0, 1}, {0}}, {{1, 1}, {91}}, {{2, 1}, {77}}};
    auto result = map.bind({{4, 5}, 6}, {2, 1}, labels);
    EXPECT_EQ(result.rows[0].index, 1u);
    EXPECT_EQ(result.rows[1].index, 0u);
    EXPECT_FALSE(result.rows[2].index);
    ASSERT_EQ(result.findings.size(), 1u);
    EXPECT_EQ(result.findings.front().severity(), fmt::Severity::blocker);
    EXPECT_EQ(result.findings.front().field.subject.object, labels[2].object);
    EXPECT_THROW((void)map.bind({}, {}, labels, {.output = 2}), std::length_error);
    labels[1].object = labels[0].object;
    EXPECT_THROW((void)map.bind({}, {}, labels), std::invalid_argument);
}

TEST(ConverterMapping, MergeNeedsApprovalAndSplitNeedsAnExplicitChoice) {
    ann::Schema from(1, {{1, "car"}, {2, "bus"}, {3, "bike"}});
    ann::Schema to(2, {{9, "vehicle"}, {4, "road"}, {5, "mountain"}});
    ann::ClassMap links[] = {{1, 9}, {2, 9}, {3, 4}, {3, 5}};
    Mapping map({3, 1}, {4, 5, 9}, from, to, links);
    Label labels[] = {{{7, 2}, {1}}, {{8, 2}, {3}}, {{9, 2}, {3, 5}}};
    auto result = map.bind({}, {}, labels);
    EXPECT_EQ(result.rows[0].index, 2u);
    EXPECT_EQ(result.rows[0].source, 1u);
    ASSERT_GE(result.findings.size(), 2u);
    EXPECT_EQ(result.findings[0].severity(), fmt::Severity::decision);
    EXPECT_FALSE(result.rows[1].target);
    EXPECT_EQ(result.rows[2].index, 1u);
    EXPECT_EQ(map.audit()->to, 2u);
    labels[2].category.choice = 9;
    EXPECT_THROW((void)map.bind({}, {}, labels), std::invalid_argument);
}
} // namespace didpix::apps::converter
