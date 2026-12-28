#include <didpix/geo/cuboids.hpp>
#include <algorithm>
#include <gtest/gtest.h>
#include <numbers>
#include <random>

namespace {

using namespace didpix::geo;
const Cuboid cube{{}, {2, 2, 2}};

TEST(Solid, PlaneCapsAndContacts) {
    auto half = clip(cube, {{}, {2, 0, 0}});
    EXPECT_EQ(half.volume, 4);
    EXPECT_EQ(half.faces.size(), 6u);
    for (const auto &face : half.faces) {
        for (auto p : face) {
            EXPECT_LE(p.x, 0);
        }
    }
    EXPECT_EQ(clip(cube, {{1, 0, 0}, {1, 0, 0}}).volume, 8);
    EXPECT_TRUE(clip(cube, {{-1, 0, 0}, {1, 0, 0}}).faces.empty());
    EXPECT_THROW((void)clip(cube, Plane{}), std::invalid_argument);
    // x+y+z >= 2 cuts a unit-leg tetrahedron from the (+,+,+) corner.
    const auto tip = clip(cube, {{1, 1, 0}, {-1, -1, -1}});
    EXPECT_NEAR(tip.volume, 1. / 6, 1e-14);
    EXPECT_EQ(tip.faces.size(), 4u);
    EXPECT_NEAR(clip(cube, {{}, {1, 2, 3}}).volume, 4, 1e-13);
}

TEST(Solid, AnalyticTiltAndCommonRigidMotion) {
    for (auto axis : {Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}}) {
        auto r = axis_angle(axis, std::numbers::pi / 4);
        const auto twist = axis_angle({-3, 2, 1}, .9);
        const Cuboid a{{2, 3, 7}, cube.size, twist}, b{a.center, a.size, then(r, twist)};
        auto score = overlap(a, b);
        EXPECT_NEAR(score.intersection_volume, 16 * (std::sqrt(2.) - 1), 1e-13);
        EXPECT_NEAR(score.iou, std::sqrt(.5), 1e-13);
        const auto solid = intersection(a, b);
        EXPECT_NEAR(solid.volume, score.intersection_volume, 1e-13);
        for (const auto &loop : solid.faces) {
            for (auto p : loop) {
                auto v = inverse(twist).apply(p - a.center);
                EXPECT_LE(std::max({std::abs(v.x), std::abs(v.y), std::abs(v.z)}), 1 + 1e-13);
            }
        }
    }
}

TEST(Solid, ContactsContainmentAndScores) {
    Cuboid list[]{cube, {{2, 0, 0}, cube.size}, {{.5, 0, 0}, {1, 1, 1}}, {{1, 0, 0}, cube.size}};
    VolumeOverlap out[4];
    overlap(cube, list, out);
    EXPECT_EQ(out[0].iou, 1);
    EXPECT_EQ(out[1].iou, 0);
    EXPECT_EQ(out[2].iou, .125);
    EXPECT_EQ(out[3].iou, 1. / 3);
    EXPECT_TRUE(intersection(cube, list[1]).faces.empty());
    overlap(list, list, out);
    for (auto s : out) {
        EXPECT_EQ(s.iou, 1);
    }
    EXPECT_THROW(overlap(cube, list, {}), std::invalid_argument);
    const auto r = axis_angle({1, 3, -2}, .64);
    const Cuboid a{{2, 5, 1}, {4, 6, 8}, r}, b{a.center + r.x_axis(), a.size, r};
    EXPECT_NEAR(overlap(a, b).intersection_volume, 144, 1e-12);
}

TEST(Solid, GeneralRotationsSymmetryAndIndependentSlices) {
    std::mt19937 gen(729);
    auto sample = [&]() { return double(gen() % 2001) / 1000. - 1; };
    for (int i = 0; i < 80; ++i) {
        Cuboid a{{}, {1, 2, 3}, axis_angle({sample(), sample(), 1}, sample())};
        Cuboid b{{sample(), sample(), sample()},
                 {2, 1.8, 1.5},
                 axis_angle({1, sample(), sample()}, sample())};
        const auto score = overlap(a, b);
        EXPECT_NEAR(score.iou, overlap(b, a).iou, 1e-12);
        // A central plane divides any centrally symmetric solid in half.
        EXPECT_NEAR(clip(b, {b.center, {1, sample(), sample()}}).volume, 2.7, 1e-12);
        if (i >= 4) {
            continue;
        }
        // Independent grid integration of the common interior, at voxel centers.
        int count = 0;
        for (int z = 0; z < 48; ++z) {
            for (int y = 0; y < 32; ++y) {
                for (int x = 0; x < 16; ++x) {
                    auto q = a.center + a.rotation.apply({(x + .5) / 16 - .5, (y + .5) / 16 - 1,
                                                          (z + .5) / 16 - 1.5});
                    count += contains(b, q);
                }
            }
        }
        EXPECT_NEAR(score.intersection_volume, count / 4096., .025);
    }
}

} // namespace
