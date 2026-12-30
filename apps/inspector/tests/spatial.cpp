#include <didpix/apps/inspector/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::inspector {

TEST(Spatial, DynamicCloudAndMissingCalibration) {
    model::Port cloud{"points",
                      tensor::DType::f32,
                      std::vector<model::Dim>{{0, 1000, "P"}, model::Dim::fixed(3)},
                      "PF",
                      "m",
                      {"x", "y", "z"},
                      {},
                      "lidar"};
    model::Port pose{"extrinsics", tensor::DType::f32,
                     std::vector<model::Dim>(2, model::Dim::fixed(4))};
    model::Signature s({cloud, pose}, {{"boxes", {}, {}}});
    Requirement req[]{{Kind::points, cloud}, {Kind::calibration, pose}};
    auto wrong = cloud;
    wrong.unit = "mm";
    std::swap(wrong.fields[0], wrong.fields[1]);
    auto r = spatial(s, req, {&wrong, 1});
    EXPECT_EQ(r.point_counts.at("points").max, 1000u);
    EXPECT_EQ(r.missing_calibration, (std::vector<std::string>{"extrinsics"}));
    EXPECT_EQ(r.issues.size(), 3u);
    EXPECT_TRUE(spatial(s, req, std::array{cloud, pose}).issues.empty());
}

TEST(Spatial, CameraOrderAndUnclassifiedPointFields) {
    model::Port views{"images",
                      tensor::DType::f32,
                      std::vector<model::Dim>{model::Dim::fixed(2), {}, {}},
                      "VHW",
                      "",
                      {},
                      {"left", "right"}};
    model::Signature s({views}, {{"out", {}, {}}});
    Requirement req{Kind::cameras, views};
    std::swap(views.sensors[0], views.sensors[1]);
    auto r = spatial(s, {&req, 1}, {&views, 1});
    ASSERT_EQ(r.issues.size(), 1u);
    EXPECT_EQ(r.issues[0].issue, model::Issue::sensors);
    req.kind = Kind::points;
    EXPECT_FALSE(spatial(s, {&req, 1}, {&views, 1}).issues.empty());
}

} // namespace didpix::apps::inspector
