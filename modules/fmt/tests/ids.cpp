#include <didpix/fmt/ids.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt {

namespace {

const Scope source{"example", 0, 1, Entity::object};
}

TEST(Ids, TypedKeysAndNamespaces) {
    auto other = source;
    other.document = 2;
    constexpr uint64_t big = 9007199254740993ULL;
    Ids ids({{source, std::string("0007"), 0, data::Ref{{0, 3}, 4}, ann::ObjectKey{0, 1}},
             {source, uint64_t(7), 1},
             {other, uint64_t(7), 0},
             {source, big, 2},
             {source, Anonymous{5, "row 2"}, 3}});
    auto row = ids.reverse(source, 0);
    ASSERT_NE(row, nullptr);
    EXPECT_EQ(row->alias()->text, "0007");
    EXPECT_EQ(row->object->version, 1u);
    EXPECT_EQ(ids.find(other, uint64_t(7))->local, 0u);
    WireId keys[]{big, std::string("0007"), uint64_t(7), big, Anonymous{6, "row 2"}};
    EXPECT_EQ(ids.resolve(source, keys), (std::vector<std::optional<uint64_t>>{2, 0, 1, 2, {}}));
    EXPECT_EQ(ids.find(source, Anonymous{5, "row 2"})->local, 3u);
    EXPECT_FALSE(ids.find(source, big - 1));
    EXPECT_THROW((void)ids.resolve(source, keys, {.output = 4}), std::length_error);
}

TEST(Ids, DuplicatesOverflowAndMismatchedEvidence) {
    Identity a{source, uint64_t(2), 7};
    auto b = a;
    b.local = 8;
    EXPECT_THROW((void)Ids({a, b}), std::invalid_argument);
    b.local = 7;
    b.external = uint64_t(3);
    EXPECT_THROW((void)Ids({a, b}), std::invalid_argument);
    EXPECT_THROW((void)Ids({a}, 6), std::range_error);
    EXPECT_THROW((void)Ids({a}, 8, {.bytes = 1}), std::length_error);
    a.object = ann::ObjectKey{0, 1};
    EXPECT_THROW((void)Ids({a}), std::invalid_argument);
}

TEST(Ids, DenseOrderIsExplicitAndInvertible) {
    Classes classes({3, 91});
    EXPECT_EQ(classes.encode(3), 0);
    EXPECT_EQ(classes.encode(91), 1);
    EXPECT_EQ(classes.decode(1), 91);
    EXPECT_FALSE(classes.encode(0));
    EXPECT_FALSE(classes.decode(2));
    Classes tail({7}, UINT64_MAX);
    EXPECT_EQ(tail.encode(7), UINT64_MAX);
    EXPECT_THROW((void)Classes({1, 2}, UINT64_MAX), std::range_error);
    EXPECT_THROW((void)Classes({3, 3}), std::invalid_argument);
}

TEST(Ids, MigrationRetainsAmbiguityAndMergeRisk) {
    ann::Schema a(1, {{1, "car"}, {2, "van"}, {3, "truck"}, {4, "old"}, {5, "plane"}});
    ann::Schema b(2, {{1, "vehicle"}, {6, "light"}, {7, "heavy"}, {8, "plane"}});
    ann::ClassMap links[]{{2, 1}, {3, 6}, {3, 7}, {4, {}}};
    ClassPlan plan(a, b, links, Classes({7, 1, 6, 8}));
    Assignment rows[]{{1}, {2}, {3}, {3, 7}, {4}, {5}};
    auto out = plan.bind(rows);
    EXPECT_TRUE(out[0].merged && out[1].merged);
    EXPECT_EQ(out[1].encoded, 1);
    EXPECT_FALSE(out[2].encoded);
    EXPECT_EQ(out[2].mapping, ann::Mapping::split);
    EXPECT_EQ(out[3].encoded, 0);
    EXPECT_EQ(out[4].mapping, ann::Mapping::retired);
    EXPECT_EQ(out[5].mapping, ann::Mapping::unresolved);
    EXPECT_TRUE(plan.audit().changes.front().renamed);
    Assignment bad[]{{3, 1}};
    EXPECT_THROW((void)plan.bind(bad), std::invalid_argument);
}

} // namespace didpix::fmt
