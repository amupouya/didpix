#include <didpix/predict/spatial.hpp>
#include <gtest/gtest.h>

#include <array>

namespace didpix::predict {
TEST(Spatial, MissingJointAndPaddedLocationPreserveIds) {
    ann::Skeleton s({{4, "ear"}, {9, "nose"}, {7, "chin"}});
    std::array f{1.f, 1.f, .9f, 2.f, 1.f, 0.f, 4.f, 1.f, 1.f};
    pipe::Path path({9, 2}, {4, 4}, {});
    auto out = joints(Matrix(f, 3, 3), s, path, .5);
    ASSERT_EQ(out.size(), 3u);
    EXPECT_EQ(out[0].point, (geo::Point2{1, 1}));
    EXPECT_FALSE(out[1].point);
    EXPECT_FALSE(out[2].point);
    EXPECT_EQ(out[2].id, 7u);
}

TEST(Spatial, BottomAnchorAndMetricConversion) {
    std::array x{100.f, 0.f, 0.f, 100.f, 200.f, 400.f, 0.f, .75f, 0.f};
    Classes c(ann::Schema(1, {{42, "car"}}), {{42}}, Activation::probability);
    geo::Pose pose({1, .01}, {2}, {}, {3, 0, 0});
    auto out = volumes(Matrix(x, 1, 9), c, pose, Anchor::lower_z);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_EQ(out[0].box.center, (geo::Point3{4, 0, 2}));
    EXPECT_EQ(out[0].frame.id, 2u);
    EXPECT_EQ(geo::volume(out[0].box), 8);
    std::array f{1.f, 2.f, 3.f, 1.f};
    ann::Skeleton s({{7, "tip"}});
    auto points = joints(Matrix(f, 1, 4), s, pose, .5);
    EXPECT_DOUBLE_EQ(points[0].point->x, 3.01);
}

TEST(Spatial, RelativeDepthStaysRelative) {
    std::array f{3.f, 0.f};
    scene::Depth d{{1, 2, 3},
                   {std::as_bytes(std::span(f)), tensor::DType::f32, tensor::Layout({1, 2})},
                   scene::Relative{}};
    std::array<scene::Reading, 2> out;
    auto w = mask::rect(0, 0, 2, 1);
    depth(d, w, out);
    EXPECT_TRUE(out[0].valid);
    EXPECT_FALSE(out[0].meters);
    EXPECT_THROW(depth(d, w, out, .3), std::invalid_argument);
}
} // namespace didpix::predict
