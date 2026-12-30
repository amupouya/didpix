#include <didpix/apps/probe/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Spatial, DepthAndHalfPixelEvidence) {
    double raw[]{0, 1000, 2500}, metres[]{0, 1, 2.5};
    EXPECT_DOUBLE_EQ(depth_scale(raw, metres).value(), .001);
    metres[2] = 2.;
    EXPECT_FALSE(depth_scale(raw, metres));
    Landmark pairs[]{{{1, 2, 10}, {20.5, 40.5}}};
    auto p = projections(geo::Camera(100, 100, 10, 20), 100, pairs);
    ASSERT_EQ(p.size(), 1u);
    EXPECT_EQ(p[0].shift, .5);
    EXPECT_FALSE(p[0].flip_y);
}

TEST(Spatial, VoxelAxesAndIndexBase) {
    geo::Grid3 grid({2, 3, 4}, {}, {1, 1, 1});
    Voxel pairs[]{{{0, 0, 0}, 1}, {{1, 0, 0}, 2}, {{0, 1, 0}, 3}, {{0, 0, 1}, 7}};
    EXPECT_EQ(indexing(grid, {pairs, 1}).size(), 6u);
    auto result = indexing(grid, pairs);
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result.front().fastest_first, (std::array{0, 1, 2}));
    EXPECT_EQ(result.front().base, 1u);
}

TEST(Spatial, PointAliasesRemainVisible) {
    std::array<float, 6> src{1, 2, 1, 3, 4, 3};
    std::array<float, 4> dst{2, 1, 4, 3};
    Capture a{{std::as_bytes(std::span(src)), tensor::DType::f32, tensor::Layout({2, 3})},
              Site::input};
    Capture b{{std::as_bytes(std::span(dst)), tensor::DType::f32, tensor::Layout({2, 2})},
              Site::input};
    auto m = features(a, b);
    EXPECT_EQ(m[0], (std::vector<size_t>{1}));
    EXPECT_EQ(m[1], (std::vector<size_t>{0, 2}));
    EXPECT_THROW((void)features(a, b, {}, 2), std::length_error);
}

} // namespace didpix::apps::probe
