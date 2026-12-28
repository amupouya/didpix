#include <didpix/ann/track.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/boxes.hpp>
#include <gtest/gtest.h>
#include <array>
#include <numbers>
#include <stdexcept>

namespace didpix::ann {

namespace {

Keyframe key(scene::Time time, double x, bool locked = false, bool generated = false) {
    return {{0, time},
            time,
            std::make_shared<const Attachment>(
                Attachment{1, {5, 1}, 2, {1}, geo::XYXY{x, 0, x + 1, 1}}),
            Visibility::visible,
            locked,
            generated};
}

TEST(Track, TimeNotFrameIndexAndExactSource) {
    constexpr scene::Time start = INT64_MAX - 40;
    auto first = key(start, 0);
    first.visibility = Visibility::occluded;
    const Track t(2, 5, {key(start + 40, 8), first});
    EXPECT_EQ(std::get<geo::XYXY>(*t.sample({0, start + 10}, 40).geometry).x1, 2);
    EXPECT_EQ(t.sample(first.at, 0).geometry.get(), &first.shape->geometry);
    EXPECT_EQ(t.sample({1, start + 10}, 40).kind, SampleKind::gap);
    EXPECT_EQ(t.sample({0, start + 10}, 39).kind, SampleKind::gap);
    EXPECT_EQ(t.window(first.at, INT64_MAX).size(), 1u);
    EXPECT_THROW(Track(1, 5, {first, first}), std::invalid_argument);
    first.visibility = Visibility::lost;
    EXPECT_EQ(interpolate(first, key(start + 40, 8), {0, start + 10}, 40).kind,
              SampleKind::barrier);
}

TEST(Track, CorrectionInvalidatesOnlyNeighbors) {
    const Track t(1, 5,
                  {key(20, 1), key(25, 2, false, true), key(30, 3, true), key(35, 4, false, true),
                   key(40, 5), key(45, 6, false, true), key(50, 7, true), key(55, 8, false, true)});
    auto u = t.correct(key(40, 9));
    ASSERT_EQ(u.keys().size(), 6u);
    EXPECT_EQ(u.keys()[1].at.time, 25);
    EXPECT_EQ(u.keys()[4].shape, t.keys()[6].shape);
    EXPECT_EQ(u.keys()[5].at.time, 55);
    EXPECT_THROW((void)t.correct(key(30, 1)), std::invalid_argument);
    EXPECT_THROW((void)t.propagate({0, 40}, std::array{key(29, 2, false, true)}, 30),
                 std::invalid_argument);
    const auto backward = t.propagate({0, 40}, std::array{key(39, 2, false, true)}, 2);
    const auto forward = t.propagate({0, 40}, std::array{key(41, 2, false, true)}, 2);
    EXPECT_EQ(backward.keys().size(), 9u);
    EXPECT_EQ(forward.keys().size(), 9u);
}

TEST(Track, LineageAndProtectedCollision) {
    const Track t(1, 5, {key(1, 0), key(2, 2, true)});
    auto [a, b] = t.split({0, 2}, 3, 4);
    EXPECT_EQ(a.parents()[0], 1u);
    const auto joined = a.merge(b, 5);
    EXPECT_EQ(joined.parents().size(), 2u);
    EXPECT_EQ(joined.keys().back().tick, 2);
    EXPECT_THROW((void)a.merge(t, 9), std::invalid_argument);
    EXPECT_THROW((void)b.merge(t, 9, Collision::left), std::invalid_argument);
}

TEST(Track, SpatialInterpolationAndUnsupportedTopology) {
    auto a = key(0, 0), b = key(2, 1);
    const Space s{1, SpaceKind::physical, {}, {}, geo::Frame{1}};
    a.shape = std::make_shared<const Attachment>(
        Attachment{1, {5, 0}, 0, s, geo::Cuboid{{0, 1, 2}, {2, 2, 2}}});
    b.shape = std::make_shared<const Attachment>(Attachment{
        1,
        {5, 0},
        1,
        s,
        geo::Cuboid{{2, 3, 4}, {4, 4, 4}, geo::axis_angle({0, 0, 1}, std::numbers::pi / 2)}});
    const auto c = std::get<geo::Cuboid>(*interpolate(a, b, {0, 1}, 2).geometry);
    EXPECT_EQ(c.center.z, 3);
    EXPECT_EQ(c.size.y, 3);
    EXPECT_NEAR(c.rotation.x_axis().y, 0.7071067811865476, 1e-12);
    a.shape =
        std::make_shared<const Attachment>(Attachment{1, {5, 0}, 0, {1}, Line{{1, 2}, {2, 3}}});
    EXPECT_EQ(interpolate(a, b, {0, 1}, 2).kind, SampleKind::incompatible);
    b.shape = a.shape;
    EXPECT_EQ(interpolate(a, b, {0, 1}, 2).kind, SampleKind::unsupported);
}

} // namespace

} // namespace didpix::ann
