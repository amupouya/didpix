#include <didpix/geo/mesh.hpp>
#include <gtest/gtest.h>

namespace {

using namespace didpix::geo;
const Mesh surface({{0, 0, 2}, {4, 0, 2}, {0, 4, 2}}, {{0, 1, 2}});

TEST(SurfaceQuery, RayDistanceBoundaryAndMisses) {
    Ray rays[]{{{1, 2, 8}, {0, 0, -3}},
               {{2, 2, 0}, {0, 0, 1}},
               {{1, 2, 5}, {0, 0, 1}},
               {{1, 2, 2}, {1, 0, 0}},
               {{3, 3, 7}, {0, 0, -1}}};
    std::optional<SurfaceHit> out[5];
    surface.hit(rays, out);
    ASSERT_TRUE(out[0]);
    EXPECT_EQ(out[0]->distance, 6);
    EXPECT_EQ(out[0]->weights, (std::array<double, 3>{.25, .25, .5}));
    ASSERT_TRUE(out[1]);
    EXPECT_EQ(out[1]->point, (Point3{2, 2, 2}));
    for (unsigned i = 2; i < 5; ++i) {
        EXPECT_FALSE(out[i]);
    }
    EXPECT_THROW((void)surface.hit(Ray{}), std::invalid_argument);
    EXPECT_THROW(surface.hit(rays, {}), std::invalid_argument);
}

TEST(SurfaceQuery, OrthogonalEdgeAndVertexProjections) {
    Point3 points[]{{1, 2, -2}, {4, 4, 2}, {-1, -1, 3}};
    std::optional<SurfaceHit> out[3];
    surface.nearest(points, out);
    for (auto h : out) {
        ASSERT_TRUE(h);
    }
    EXPECT_EQ(out[0]->point, (Point3{1, 2, 2}));
    EXPECT_EQ(out[1]->point, (Point3{2, 2, 2}));
    EXPECT_EQ(out[2]->point, (Point3{0, 0, 2}));
    EXPECT_NEAR(out[2]->distance, std::sqrt(3.), 1e-14);
    EXPECT_THROW((void)surface.nearest({0, 0, NAN}), std::invalid_argument);
}

TEST(SurfaceQuery, SpatialIndexKeepsFirstSourceFace) {
    std::vector<Point3> points;
    std::vector<Face> faces;
    for (std::size_t i = 0; i < 101; ++i) {
        double z = (37 * i) % 101;
        points.insert(points.end(), {{0, 0, z}, {1, 0, z}, {0, 1, z}});
        faces.push_back({3 * i, 3 * i + 1, 3 * i + 2});
    }
    faces.push_back(faces[0]);
    const Mesh m(points, faces);
    for (std::size_t i = 0; i < 101; ++i) {
        auto q = points[3 * i] + Vec3{.25, .25, .4};
        const auto nearest = m.nearest(q), hit = m.hit({q, {0, 0, -1}});
        ASSERT_TRUE(nearest);
        ASSERT_TRUE(hit);
        EXPECT_EQ(nearest->face, i);
        EXPECT_EQ(hit->face, i);
    }
}

} // namespace
