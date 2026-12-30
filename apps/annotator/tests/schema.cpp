#include <didpix/apps/annotator/schema.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::annotator {

TEST(Schema, RenameAndMergeIdentifyEveryAffectedSplit) {
    ann::Schema from(1, {{1, "car"}, {2, "bus"}, {3, "tree"}}),
        to(2, {{1, "vehicle", {"car"}}, {3, "tree"}});
    ann::ClassMap merge{2, 1};
    Assignment rows[]{{{}, 1, 1, 1}, {{}, 1, 2, 2}, {{}, 1, 3, 2}, {{}, 1, 2, {}}};
    auto r = impact(from, to, {&merge, 1}, rows);
    ASSERT_EQ(r.affected.size(), 3u);
    EXPECT_EQ(r.affected[0].split, 1u);
    EXPECT_EQ(r.affected[1].split, 2u);
    ASSERT_EQ(r.remap.size(), 2u);
    EXPECT_EQ(r.remap[0].label, 2u);
    EXPECT_EQ(to.resolve("car")->id, 1u);
}

TEST(Schema, AmbiguousClassRequiresReassignmentAndStaleRowsFail) {
    ann::Schema a(1, {{1, "object"}}), b(2, {{2, "cat"}, {3, "dog"}});
    ann::ClassMap map[]{{1, 2}, {1, 3}};
    Assignment row{{}, 1, 1};
    auto r = impact(a, b, map, {&row, 1});
    EXPECT_EQ(r.migration.changes[0].mapping, ann::Mapping::split);
    EXPECT_EQ(r.remap.size(), 1u);
    row.version = 2;
    EXPECT_THROW((void)impact(a, b, map, {&row, 1}), std::invalid_argument);
}

TEST(Schema, AddedOptionalAttributeChangesTheEditorButNotIdentity) {
    ann::Schema old(1, {{1, "shoe"}});
    ann::Class shoe{1, "shoe"};
    shoe.attributes = ann::Attributes({{7, "size", ann::FieldType::i64}});
    ann::Schema next(2, {shoe});
    Assignment row{{}, 1, 1};
    auto result = impact(old, next, {}, {&row, 1});
    EXPECT_EQ(result.affected.size(), 1u);
    EXPECT_TRUE(result.remap.empty());
}

TEST(Schema, UnchangedFieldAndRevisedRangeHaveDifferentEditorImpact) {
    auto schema = [](uint64_t version, int64_t upper) {
        ann::Class shoe{1, "shoe"};
        ann::Field size{7, "size", ann::FieldType::i64};
        size.low = int64_t{1};
        size.high = upper;
        shoe.attributes = ann::Attributes({size});
        return ann::Schema(version, {shoe});
    };
    Assignment row{{}, 1, 1};
    const auto from = schema(1, 48);
    EXPECT_TRUE(impact(from, schema(2, 48), {}, {&row, 1}).affected.empty());
    const auto changed = impact(from, schema(2, 45), {}, {&row, 1});
    ASSERT_EQ(changed.affected.size(), 1u);
    EXPECT_EQ(changed.affected.front().label, 1u);
    EXPECT_TRUE(changed.remap.empty());
}
} // namespace didpix::apps::annotator
