#include <didpix/fmt/kitti.hpp>
#include <gtest/gtest.h>
#include <numbers>

namespace didpix::fmt::kitti {

namespace {

io::Reader source(std::string_view text) {
    return io::Reader(std::as_bytes(std::span(text)));
}

const File object{Mode::object, 7}, track{Mode::tracking, 8};
const std::string car = "Car 0.25 1 0.15 3 4 200 60 2 3 5 1 2 9 -1.5707963267948966 4.75";
const std::string ignored = "DontCare -1 -1 -10 1 4 10 12 -1 -1 -1 -1000 -1000 -1000 -10";
const std::string keyframe = "7 21 Car 2 3 -10 0 0 20 30 2 2 4 0 2 10 0";
const std::string projection = "P2: 700 0 300 42 0 700 160 0 0 0 1 0.002\n";
const std::string matrices =
    projection + "R0_rect: 1 0 0 0 1 0 0 0 1\nTr_velo_to_cam: 0 -1 0 2 0 0 -1 0 1 0 0 0";
const ExportKey key{profile(Mode::object).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "camera 2"};

} // namespace

TEST(KittiObject, CameraAxesAndIndependentObservationAngle) {
    auto d = read(source(car), object, {.chunk = 1});
    auto &r = d.rows.at(0);
    EXPECT_EQ(r.frame, 7u);
    EXPECT_FALSE(r.track);
    EXPECT_EQ(r.pixels, (geo::XYXY{3, 4, 200, 60}));
    EXPECT_EQ(r.score, 4.75);
    auto b = cuboid(r);
    ASSERT_TRUE(b);
    EXPECT_EQ(b->center, (geo::Point3{1, 1, 9}));
    EXPECT_EQ(b->size, (geo::Vec3{5, 2, 3}));
    EXPECT_NEAR(b->rotation.x_axis().z, 1, 1e-14);
    b->rotation = geo::axis_angle({0, 1, 0}, 0.5);
    auto updated = replace(r, *b);
    EXPECT_NEAR(updated.yaw, 0.5, 1e-15);
    EXPECT_EQ(updated.alpha, 0.15);
    EXPECT_EQ(updated.bottom.y, 2);
    b->rotation = geo::axis_angle({1, 0, 0}, 0.01);
    EXPECT_THROW((void)replace(r, *b), Invalid);
}

TEST(KittiObject, SentinelsAndPartialEvidence) {
    auto d = read(source(ignored + "\r\nCar -1 -1 -10 10 0 30 60 0 2 4 1 -1000 2 -1"), object);
    EXPECT_TRUE(d.rows[0].ignored());
    EXPECT_FALSE(cuboid(d.rows[0]));
    EXPECT_FALSE(d.rows[1].ignored());
    EXPECT_FALSE(cuboid(d.rows[1]));
    EXPECT_EQ(d.rows[1].dimensions.width, 2);
    auto e = check(d, {}, key);
    std::string text;
    (void)e.write(key, Part::labels,
                  [&](auto v) { text.append(reinterpret_cast<const char *>(v.data()), v.size()); });
    EXPECT_TRUE(text.starts_with(ignored));
    EXPECT_THROW((void)e.write(key, Part::calibration, [](auto) { FAIL(); }), Invalid);
}

TEST(KittiTracking, FrameAndTruncationAreProfileSpecific) {
    auto d = read(
        source(keyframe + "\n8 -1 " + ignored + "\n12 21 Car 0 0 0 0 0 4 5 1 2 3 0 1 2 0"), track);
    ASSERT_EQ(d.rows.size(), 3u);
    EXPECT_EQ(d.rows[0].truncated, 2);
    EXPECT_EQ(d.rows[1].track, -1);
    EXPECT_EQ(d.rows[2].track, 21);
    EXPECT_EQ(d.rows[2].frame, 12u);
    EXPECT_THROW((void)read(source("7 21 " + car), track), Invalid);
    EXPECT_THROW((void)read(source(keyframe + "\n" + keyframe), track), Invalid);
    EXPECT_THROW((void)read(source(keyframe.substr(5)), object), Invalid);
    EXPECT_THROW((void)read(source(keyframe), object), Invalid);
}

TEST(KittiCalibration, ExactResourceMatrixAndDialect) {
    auto c = calibration(source(matrices), object, {4, 5});
    auto d = read(source(car), object);
    ASSERT_TRUE(c.projection[2]);
    EXPECT_EQ((*c.projection[2])[3], 42);
    EXPECT_EQ((*c.projection[2])[11], 0.002);
    EXPECT_EQ((*c.lidar_camera)[1], -1);
    auto views = kitti::bind(d, c, {4, 5});
    EXPECT_EQ(views[0].frame, 7u);
    EXPECT_THROW((void)kitti::bind(d, c, {4, 6}), Invalid);
    EXPECT_THROW((void)kitti::bind(d, c, {4, 5}, 3), Invalid);
    EXPECT_THROW((void)calibration(source(matrices), track, {4, 5}), Invalid);
    auto tc = calibration(source(projection + "R_rect 1 0 0 0 1 0 0 0 1"), track, {4, 5});
    EXPECT_THROW((void)kitti::bind(d, tc, {4, 5}), Invalid);
    EXPECT_THROW((void)calibration(source(projection + projection), object, {4, 5}), Invalid);
    EXPECT_THROW((void)calibration(source("P2: 1 0"), object, {4, 5}), Invalid);
    EXPECT_THROW((void)calibration(source(""), object, {4, 5}), Invalid);
    auto e = check(d, c, key);
    std::string text;
    (void)e.write(key, Part::calibration,
                  [&](auto v) { text.append(reinterpret_cast<const char *>(v.data()), v.size()); });
    EXPECT_NE(text.find(projection), text.npos);
    auto copy = calibration(source(text), object, {4, 5});
    EXPECT_EQ(copy.projection, c.projection);
    EXPECT_EQ(copy.rectification, c.rectification);
    EXPECT_EQ(copy.lidar_camera, c.lidar_camera);
}

TEST(KittiCalibration, TrackingKeysPreserveCameraSlotsAndTranslations) {
    constexpr auto input = "P0 320 0 40 0 0 321 20 0 0 0 1 0\n"
                           "P3: 700 0 60 -35 0 701 30 0 0 0 1 0\n"
                           "R_rect: 1 0 0 0 1 0 0 0 1\n"
                           "Tr_imu_velo 1 0 0 3 0 1 0 4 0 0 1 5";
    const auto calib = calibration(source(input), track, {4, 5}, {.chunk = 1});
    ASSERT_TRUE(calib.projection[0]);
    EXPECT_FALSE(calib.projection[1]);
    EXPECT_FALSE(calib.projection[2]);
    ASSERT_TRUE(calib.projection[3]);
    EXPECT_EQ((*calib.projection[0])[5], 321);
    EXPECT_EQ((*calib.projection[3])[3], -35);
    ASSERT_TRUE(calib.imu_lidar);
    EXPECT_EQ((*calib.imu_lidar)[3], 3);
    EXPECT_EQ((*calib.imu_lidar)[7], 4);
    EXPECT_EQ((*calib.imu_lidar)[11], 5);
}

TEST(KittiCalibration, OptionalColonDoesNotCreateAnotherCamera) {
    const auto duplicate = projection + "P2 700 0 300 42 0 700 160 0 0 0 1 0.002";
    EXPECT_THROW((void)calibration(source(duplicate), object, {4, 5}), Invalid);
    const auto unknown = projection + "P4: 700 0 300 42 0 700 160 0 0 0 1 0.002";
    EXPECT_THROW((void)calibration(source(unknown), object, {4, 5}), Invalid);
}

TEST(KittiObject, BoundsBatchesAndDelivery) {
    std::string file;
    for (size_t i = 0; i < 2048; ++i) {
        file += car + "\n";
    }
    EXPECT_EQ(scan(source(file), object), 2048u);
    EXPECT_THROW((void)scan(source(file), object, {}, {.rows = 17}), std::length_error);
    EXPECT_THROW((void)scan(source(file), object, {}, {.line = 10}), std::length_error);
    EXPECT_THROW((void)read(source(car + " junk"), object), Invalid);
    EXPECT_THROW((void)read(source(ignored + " nan"), object), Invalid);
    std::stop_source stop;
    EXPECT_THROW((void)scan(source(file), object,
                            [&](size_t line, auto &&) {
                                if (line == 2) {
                                    stop.request_stop();
                                }
                            },
                            {.stop = stop.get_token()}),
                 std::system_error);
    auto e = check(read(source(car), object), {}, key, {}, {}, {.chunk = 11});
    uint64_t accepted = 9;
    auto stale = key;
    ++stale.resources.revision;
    EXPECT_THROW(
        (void)e.write(stale, Part::labels, [](auto) { FAIL(); }, &accepted), std::exception);
    EXPECT_EQ(accepted, 0u);
    EXPECT_THROW((void)e.write(
                     key, Part::labels,
                     [&](auto) {
                         if (accepted) {
                             throw std::runtime_error("full");
                         }
                     },
                     &accepted),
                 std::runtime_error);
    EXPECT_EQ(accepted, 11u);
}

} // namespace didpix::fmt::kitti
