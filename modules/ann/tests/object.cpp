#include <didpix/ann/object.hpp>
#include <gtest/gtest.h>
#include <array>
#include <stdexcept>

namespace didpix::ann {

TEST(Object, ClassificationOwnershipAndIdentity) {
    const Schema schema(5, {{7, "bike"}, {3, "vehicle"}}, {1, 2});
    Object a{{0, 8}, 42, 5, {{7, {}, true, 0.5}, {3}}, Subject::sample, Origin::imported};
    validate(a, schema, {1, 0, 0, 0, 0});
    auto copy = clone(a, UINT64_MAX);
    copy.labels.front().id = 3;
    EXPECT_TRUE(a.labels.front().uncertain);
    EXPECT_EQ(a.labels.front().id, 7u);
    EXPECT_EQ(copy.source, a.key);
    EXPECT_EQ(copy.key, (ObjectKey{UINT64_MAX, 0}));
    EXPECT_THROW(validate(copy, schema, {}), std::invalid_argument);
    EXPECT_THROW((void)clone(a, 0), std::invalid_argument);
    ++a.schema;
    EXPECT_THROW(validate(a, schema, {}), std::invalid_argument);
}

TEST(Object, ClassSpecificFieldsAndUncertainty) {
    Class c{3, "shoe"};
    c.attributes = Attributes({{7, "side", FieldType::choice, true, 1, 1, {}, {}, {"L", "R"}}});
    Schema s(1, {c});
    Object o{{5, 0}, 2, 1, {{3, {{7, {"L"}}}}}, Subject::part};
    const AttrBudget budget{1, 1, 1, 1, 1};
    validate(o, s, budget);
    o.labels[0].attributes.clear();
    EXPECT_THROW(validate(o, s, budget), std::invalid_argument);
    o.labels[0].confidence = 1.1;
    EXPECT_THROW(validate(o, s, budget), std::invalid_argument);
}

TEST(Object, HierarchyAndDirectedRelations) {
    using enum RelationKind;
    const ObjectId ids[]{9, 1, 3};
    const Relation ok[]{{3, 1, member}, {9, 3, part}, {1, 9, directed}, {9, 1, directed}};
    validate_relations(ids, ok);
    for (auto &bad : std::vector<std::vector<Relation>>{{{3, 1, part}, {1, 3, member}},
                                                        {{3, 2, part}},
                                                        {{1, 1, directed}},
                                                        {{1, 3, part}, {1, 3, part}}}) {
        EXPECT_THROW(validate_relations(ids, bad), std::invalid_argument);
    }
    EXPECT_THROW(validate_relations(std::array<ObjectId, 2>{1, 1}, {}), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(validate_relations(ids, ok, stop.get_token()), std::runtime_error);
}

} // namespace didpix::ann
