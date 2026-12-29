#include <didpix/apps/annotator/labels.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Labels, FavoritesMultipleClassesAndRequiredFields) {
    ann::Class c{4, "shoe", {"boot"}};
    c.attributes =
        ann::Attributes({{7, "side", ann::FieldType::choice, true, 1, 1, {}, {}, {"L", "R"}}});
    ann::Schema s(9, {c, {3, "pair"}}, {1, 2});
    std::string_view names[]{"boot", "pair"};
    EXPECT_EQ(favorite(s, names, 1), 4u);
    auto value = label(s, 5, 7, {{4, {{7, {"L"}}}}, {3, {}, true}});
    EXPECT_TRUE(value.labels.back().uncertain);
    EXPECT_EQ(value.schema, 9u);
    EXPECT_THROW((void)label(s, 5, 7, {{4}}), std::invalid_argument);
    EXPECT_THROW((void)favorite(s, names, 0), std::out_of_range);
}

TEST(Labels, ExplicitNegativeRequiresExhaustiveClearScope) {
    ann::Schema s(1, {{1, "car"}});
    ann::Coverage empty{{1, {1}, 7}, ann::Examination::unseen, ann::LabelFile::empty};
    using enum ann::Examination;
    EXPECT_FALSE(examine(empty, partial, s).negative.eligible());
    EXPECT_FALSE(examine(empty, complete, s).negative.eligible());
    EXPECT_THROW((void)examine(empty, negative, s), std::invalid_argument);
    ann::Fact f{1, 1, 1, ann::Intersection::yes, ann::FactKind::uncertain};
    EXPECT_THROW((void)examine(empty, negative, s, {&f, 1}, true), std::invalid_argument);
    EXPECT_TRUE(examine(empty, negative, s, {}, true).negative.eligible());
    empty.ignored = true;
    EXPECT_EQ(examine(empty, partial, s).negative.reason, ann::Exclusion::ignored);
}

} // namespace didpix::apps::annotator
