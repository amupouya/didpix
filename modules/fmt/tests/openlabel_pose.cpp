#include <didpix/fmt/openlabel.hpp>
#include <gtest/gtest.h>
namespace didpix::fmt::openlabel {
namespace {
Document parse(Text text) {
    return read(io::Reader(std::as_bytes(std::span(text))));
}
} // namespace
TEST(OpenLabelPose, TwoCuboidConventions) {
    auto doc = parse(
        R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},"objects":{"1":{"name":"car","type":"car",
"object_data":{"cuboid":[{"name":"e","val":[1,2,3,0,0,1.5707963267948966,4,5,6]},
{"name":"q","val":[1,2,3,0,0,0.7071067811865476,0.7071067811865476,4,5,6]}],
"poly3d":[{"name":"path","val":[0,1,2,3,4,5],"closed":false}]}}}}})");
    auto &data = doc.evidence().data;
    ASSERT_EQ(data.size(), 3u);
    for (size_t i : {0, 1}) {
        auto &b = std::get<geo::Cuboid>(data[i].geometry);
        EXPECT_EQ(b.size, (geo::Vec3{4, 5, 6}));
        EXPECT_EQ(b.center, (geo::Point3{1, 2, 3}));
        EXPECT_NEAR(b.rotation.x_axis().y, 1, 1e-14);
        EXPECT_NEAR(b.rotation.y_axis().x, -1, 1e-14);
    }
    EXPECT_EQ(std::get<std::vector<geo::Point3>>(data.back().geometry).at(1),
              (geo::Point3{3, 4, 5}));
}
TEST(OpenLabelPose, ParentCyclesAndMissingTransforms) {
    EXPECT_THROW(
        (void)parse(
            R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},"coordinate_systems":{"a":{"type":"local_cs","parent":"b"},"b":{"type":"local_cs","parent":"a"}}}})"),
        Invalid);
    auto d = parse(R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},"coordinate_systems":{
"cam":{"type":"sensor_cs","parent":"base","pose_wrt_parent":{"quaternion":[0,0,0,1],"translation":[2,0,0]}},
"base":{"type":"local_cs","parent":"world"},"world":{"type":"scene_cs","parent":""}},
"frames":{"7":{"frame_properties":{"transforms":{"baseWorld":{"src":"base","dst":"world",
"transform_src_to_dst":{"matrix4x4":[0,-1,0,10,1,0,0,0,0,0,1,2,0,0,0,1]}}}}}}}})");
    EXPECT_FALSE(d.pose("cam", "world"));
    EXPECT_FALSE(d.pose("cam", "world", 8));
    auto world = d.pose("cam", "world", 7);
    ASSERT_TRUE(world);
    auto p = world->apply({1, 0, 0});
    EXPECT_NEAR(p.x, 10, 1e-14);
    EXPECT_NEAR(p.y, 3, 1e-14);
    EXPECT_NEAR(p.z, 2, 1e-14);
    EXPECT_NEAR(d.pose("world", "cam", 7)->apply({10, 3, 2}).x, 1, 1e-14);
    EXPECT_THROW((void)d.pose("ghost", "world"), Invalid);
}
} // namespace didpix::fmt::openlabel
