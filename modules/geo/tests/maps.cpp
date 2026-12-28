#include <didpix/geo/maps.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace {

using namespace didpix::geo;

TEST(Matrix, CompositionInApplicationOrderAndInverse) {
    const auto m = then(crop({10, 5}), scale(2, 3));
    auto q = map_point(m, {11, 7});
    EXPECT_NEAR(q.point.x, 2, 1e-13);
    EXPECT_NEAR(q.point.y, 6, 1e-13);
    auto p = map_point(inverse(m), {2, 6});
    EXPECT_NEAR(p.point.x, 11, 1e-13);
    EXPECT_NEAR(p.point.y, 7, 1e-13);
    EXPECT_EQ(map_point(rotate(std::numbers::pi / 2, {1, 2}), {4, 2}).point, (Point2{1, 5}));
}

TEST(Matrix, HomogeneousSignAndBatch) {
    const auto offset = then(translate({-5, -8}), scale(3, 5));
    EXPECT_EQ(map_point(offset, {5, 8}).point, (Point2{0, 0}));
    const Map2 m({1, 0, 0, 0, 1, 0, 1, 0, 1});
    Point2 in[]{{-2, 3}, {-1, 4}, {1, 6}};
    Mapped out[3];
    map_points(m, in, out);
    EXPECT_EQ(out[0].side, -1);
    EXPECT_EQ(out[1].side, 0);
    EXPECT_EQ(out[2].side, 1);
    EXPECT_EQ(out[2].point, (Point2{0.5, 3}));
    EXPECT_EQ(map_point(inverse(m), {.5, 3}).point, (Point2{1, 6}));
    EXPECT_THROW(map_points(m, in, std::span{out}.first(2)), std::invalid_argument);
}

TEST(Matrix, InvalidAndScaledInputs) {
    EXPECT_THROW((void)scale(0, 1), std::invalid_argument);
    EXPECT_THROW((void)translate({NAN, 0}), std::invalid_argument);
    EXPECT_THROW((void)map_point({}, {0, INFINITY}), std::invalid_argument);
    for (double s : {1e-250, 1e250}) {
        auto m = Map2({s, 0, 0, 0, s, 0, 0, 0, s});
        EXPECT_EQ(map_point(inverse(m), {2, 3}).point, (Point2{2, 3}));
    }
}

TEST(Pixels, HalfPixelAndEdgeConventions) {
    EXPECT_EQ(map_point(resize({2, 3}, {4, 9}, Pixels::centers), {0, 0}).point, (Point2{.5, 1}));
    EXPECT_EQ(map_point(resize({2, 3}, {4, 9}), {2, 3}).point, (Point2{4, 9}));
    EXPECT_EQ(map_point(flip({8, 9}, true, true, Pixels::centers), {2, 4}).point, (Point2{5, 4}));
    EXPECT_EQ(map_point(flip({8, 9}, true, false), {0, 4}).point, (Point2{8, 4}));
    EXPECT_THROW((void)resize({0, 1}, {1, 1}), std::invalid_argument);
}

TEST(Pixels, ExactIntegerFitAndAsymmetricPadding) {
    auto a = letterbox({4, 2}, {7, 7});
    EXPECT_EQ(a.resized.height, 4u);
    EXPECT_EQ(a.top, 1u);
    EXPECT_EQ(a.bottom, 2u);
    auto p = map_point(a.map, {4, 2}).point;
    EXPECT_NEAR(p.x, 7, 1e-14);
    EXPECT_NEAR(p.y, 5, 1e-14);
    auto b = letterbox({1, UINT32_MAX}, {4, 4});
    EXPECT_EQ(b.left, 1u);
    EXPECT_EQ(b.right, 2u);
    auto c = letterbox({UINT32_MAX, UINT32_MAX}, {UINT32_MAX, UINT32_MAX});
    EXPECT_EQ(c.resized.width, UINT32_MAX);
}

} // namespace
