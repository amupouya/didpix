#include <didpix/geo/mesh.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::geo;

TEST(Surface, PhysicalAreaAndWinding) {
    const Mesh m({{1, 2, 3}, {4, 2, 3}, {1, 6, 3}, {1, 2, 8}}, {{0, 1, 2}, {0, 1, 3}});
    EXPECT_DOUBLE_EQ(m.area(), 13.5);
    EXPECT_EQ(m.measure(0).normal, (Vec3{0, 0, 1}));
    EXPECT_EQ(m.measure(1).normal, (Vec3{0, -1, 0}));
    EXPECT_EQ(m.measure(1).area, 7.5);
    EXPECT_THROW((void)m.measure(2), std::out_of_range);
}

TEST(Surface, InvalidIndexAndGeometry) {
    const std::vector<Point3> v{{0, 0, 1}, {1, 1, 1}, {2, 2, 1}};
    for (auto f : {Face{0, 1, 2}, Face{0, 0, 1}, Face{0, 1, 3}}) {
        EXPECT_THROW((void)Mesh(v, {f}), std::invalid_argument);
    }
    EXPECT_THROW((void)Mesh({{1, NAN, 0}}, {}), std::invalid_argument);
    EXPECT_FALSE(Mesh({}, {}).nearest({}));
}

} // namespace
