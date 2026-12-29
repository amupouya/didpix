#include <didpix/apps/doctor/shapes.hpp>
#include <gtest/gtest.h>
#include <cmath>

namespace didpix::apps::doctor {

TEST(Shapes, MalformedMiddleAndExactDuplicateWitness) {
    Box items[]{{{2, {1, 1}}, 8, 4, {0, 0, 2, 2}}, {{2, {2, 1}}, 2, 4, {0, NAN, 1, 1}},
                {{2, {3, 1}}, 3, 4, {0, 0, 2, 2}}, {{2, {4, 1}}, 4, 5, {0, 0, 2, 2}},
                {{2, {5, 1}}, 5, 4, {2, 3, 1, 4}}, {{2, {6, 1}}, 6, 4, {4, 0, 5, 1}}};
    Report r({1, 1});
    boxes(r, {{1, 8}, 1}, items, {0, 0, 4, 4}, 4);
    auto f = r.findings();
    ASSERT_EQ(f.size(), 5u);
    EXPECT_EQ(f[0].rule, Rule::nonfinite);
    EXPECT_EQ(f[1].rule, Rule::invalid_shape);
    EXPECT_EQ(f[2].rule, Rule::outside);
    EXPECT_EQ(f[3].rule, Rule::small);
    EXPECT_EQ(f[3].measured, 1.);
    EXPECT_EQ(f[4].rule, Rule::duplicate_shape);
    EXPECT_EQ(f[4].where.subject, 8u);
    EXPECT_EQ(f[4].where.detail, 3u);
}

TEST(Shapes, OriginalMaskOccupancyAndInvalidCuboid) {
    using Cells = decltype(ann::Region::cells);
    ann::Attachment region{1, {1, 1}, 1, {1}, ann::Region{Cells({5, 5}, {{0, 1, 2, 4}})}};
    Report r({1, 1});
    shapes(r, {{1, 1}, 1}, 2, {&region, 1}, {{1}, mask::Shape{5, 5}}, {.cells = 3});
    ann::Space s{2, ann::SpaceKind::physical, {}, {}, geo::Frame{1}};
    ann::Attachment volume{2, {1, 1}, 1, s, geo::Cuboid{{}, {1, -2, 3}}};
    shapes(r, {{1, 1}, 1}, 2, {&volume, 1}, {s});
    ASSERT_EQ(r.total(), 2u);
    EXPECT_EQ(r.findings()[0].measured, 2.);
    EXPECT_EQ(r.findings()[1].rule, Rule::invalid_shape);
}
} // namespace didpix::apps::doctor
