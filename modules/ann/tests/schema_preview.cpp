#include <didpix/ann/schema.hpp>
#include <gtest/gtest.h>
#include <stdexcept>

namespace didpix::ann {

TEST(SchemaPreview, ExplicitMergeSplitRetirementAndNoNameGuessing) {
    Schema a(1, {{1, "auto"}, {2, "van"}, {3, "truck"}, {4, "old"}, {5, "plane"}});
    Schema b(2, {{1, "car", {"auto"}}, {6, "light"}, {7, "heavy"}, {8, "plane"}}, {1, 2});
    const ClassMap links[]{{4, {}}, {3, 7}, {2, 1}, {3, 6}};
    auto p = preview(a, b, links, 9, 0);
    ASSERT_EQ(p.changes.size(), 6u);
    EXPECT_EQ(p.added, (std::vector<ClassId>{6, 7, 8}));
    EXPECT_TRUE(p.changes[0].merged && p.changes[0].renamed);
    EXPECT_TRUE(p.changes[1].merged);
    EXPECT_EQ(p.changes[2].mapping, Mapping::split);
    EXPECT_EQ(p.changes[2].link.target, 6u);
    EXPECT_EQ(p.changes[3].link.target, 7u);
    EXPECT_EQ(p.changes[4].mapping, Mapping::retired);
    EXPECT_EQ(p.changes[5].mapping, Mapping::unresolved);
    EXPECT_EQ(a.find(1)->name, "auto");
    EXPECT_EQ(b.resolve("auto")->id, 1u);
    EXPECT_THROW((void)preview(a, b, links, 8, 0), std::length_error);
}

TEST(SchemaPreview, ReportsOnlyPotentiallyIncompatibleFields) {
    Class a{1, "a"}, b{1, "b"};
    using enum FieldType;
    a.attributes = Attributes({{1, "old", text},
                               {2, "x", text},
                               {3, "c", choice, true, 1, 2, {}, {}, {"a", "b"}},
                               {4, "lo", real, false, 1, 1, 0., 1.},
                               {6, "ok", u64, false, 1, 1, {}, {}, {UINT64_MAX}}});
    b.attributes = Attributes({{2, "x", boolean},
                               {3, "c", choice, true, 1, 1, {}, {}, {"b"}},
                               {4, "lo", real, false, 1, 1, 0., 2.},
                               {5, "new", real, true},
                               {6, "ok", u64, false, 1, 1, UINT64_MAX, UINT64_MAX}});
    const Schema x(7, {a}), y(8, {b});
    const ClassMap link{1, 1};
    const auto p = preview(x, y, {}, 1, 5);
    EXPECT_EQ(p.conflicts, (std::vector<FieldConflict>{{link, 1, FieldRisk::removed},
                                                       {link, 2, FieldRisk::type},
                                                       {link, 3, FieldRisk::count},
                                                       {link, 3, FieldRisk::values},
                                                       {link, 5, FieldRisk::required}}));
    EXPECT_THROW((void)preview(x, y, {}, 1, 4), std::length_error);
}

TEST(SchemaPreview, RejectsAmbiguityAndCancellation) {
    Schema a(0, {{0, "a"}}), b(1, {{1, "b"}});
    EXPECT_THROW((void)preview(a, a, {}, 4, 4), std::invalid_argument);
    for (const auto &bad : std::vector<std::vector<ClassMap>>{
             {{0, {}}, {0, 1}}, {{0, 1}, {0, 1}}, {{0, 9}}, {{9, 1}}}) {
        EXPECT_THROW((void)preview(a, b, bad, 4, 4), std::invalid_argument);
    }
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)preview(a, b, {}, 4, 4, stop.get_token()), std::runtime_error);
}

} // namespace didpix::ann
