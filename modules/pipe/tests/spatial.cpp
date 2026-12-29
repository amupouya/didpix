#include <didpix/pipe/spatial.hpp>
#include <gtest/gtest.h>

namespace didpix::pipe {

namespace {
const Spatial reframe{Motion::reframe, {7, {1, 2}, geo::Pose({1}, {2}, {}, {3, 0, 0})}};
}

TEST(Spatial, ReframeCompensatesCameraWhilePerturbationMovesSubject) {
    const std::array points{geo::Point3{1, 2, 8}};
    const std::array boxes{geo::Cuboid{points.front(), {2, 4, 6}}};
    std::array<geo::Point3, 1> moved;
    std::array<geo::Cuboid, 1> derived;
    move_points(reframe, points, moved);
    move_boxes(reframe, boxes, derived);
    EXPECT_EQ(moved[0], (geo::Point3{4, 2, 8}));
    EXPECT_EQ(derived[0].center, moved[0]);
    const geo::Pose camera({1}, {3}, {}, {-1, 0, 0});
    EXPECT_EQ(camera_pose(reframe, camera).apply(moved[0]), (geo::Point3{0, 2, 8}));
    Spatial synthetic{Motion::perturb, {7, {1, 2}, geo::Pose({1}, {1}, {}, {3, 0, 0})}};
    EXPECT_EQ(camera_pose(synthetic, camera).apply(moved[0]), (geo::Point3{3, 2, 8}));
    synthetic.step.pose = reframe.step.pose;
    EXPECT_THROW(move_points(synthetic, points, moved), std::invalid_argument);
}

TEST(Spatial, DensityReductionRetainsSparsePointIDs) {
    const std::array points{geo::Point3{.1, 0, 0}, geo::Point3{.3, 0, 0}, geo::Point3{2, 0, 0}};
    scene::Attributes attributes({1, 2, 3}, 3, {}, {90, 40, 10});
    const uint8_t keep[]{1, 1, 0};
    std::array sweeps{scene::Sweep{points, attributes, geo::Pose({1}, {1}), {}, keep}};
    const geo::Grid3 grid({3, 1, 1}, {}, {1, 1, 1});
    auto result = cloud(sweeps, &grid, 3);
    ASSERT_EQ(result.points.size(), 2u);
    EXPECT_EQ(result.dropped, (std::vector<scene::Ref>{{{1, 2, 3}, 10}}));
    auto preview = thin(sweeps, grid, 3);
    EXPECT_EQ(preview.offsets, (std::vector<size_t>{0, 2}));
    EXPECT_EQ(preview.points[0].ref.index, 40u);
    EXPECT_EQ(preview.contributors[1].index, 90u);
    EXPECT_THROW((void)cloud(sweeps, nullptr, 2), std::length_error);
}

TEST(Spatial, MeshCornersRetainFaceAndVertexSources) {
    const scene::Source source{1, 2, 3};
    scene::Surface surface(geo::Mesh({{0, 0, 0}, {1, 0, 0}, {0, 2, 0}}, {{0, 1, 2}}),
                           scene::Attributes(source, 3, {}, {10, 20, 30}),
                           scene::Attributes(source, 1, {}, {90}));
    const auto result = faces(reframe, surface, std::array<size_t, 1>{0}, 1);
    EXPECT_EQ(result.at(0).face.index, 90u);
    EXPECT_EQ(result[0].vertices[2].index, 30u);
    EXPECT_EQ(result[0].positions[2], (geo::Point3{3, 2, 0}));
    EXPECT_THROW((void)faces(reframe, surface, std::array<size_t, 1>{1}, 1), std::out_of_range);
}

TEST(Spatial, VoxelWindowPreservesGlobalSourceAndUnknownState) {
    const std::array<std::byte, 8> bytes{};
    scene::Volume volume({1, 2, 3}, {1}, geo::Grid3({2, 2, 2}, {}, {2, 2, 2}),
                         tensor::View(bytes, tensor::DType::u8, tensor::Layout({2, 2, 2})));
    auto result = voxels(reframe, volume, {1, 0, 1}, {2, 2, 2}, 2);
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0].cell.index, 5u);
    EXPECT_EQ(result[1].cell.index, 7u);
    EXPECT_EQ(result[0].center, (geo::Point3{6, 1, 3}));
    EXPECT_EQ(result[0].state, scene::State::unknown);
    EXPECT_THROW((void)voxels(reframe, volume, {}, {2, 2, 2}, 7), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)voxels(reframe, volume, {}, {2, 2, 2}, 8, stop.get_token()),
                 std::runtime_error);
}

} // namespace didpix::pipe
