#include <didpix/pipe/labels.hpp>
#include <gtest/gtest.h>

namespace didpix::pipe {

TEST(Labels3D, ReframingPreservesOriginalCuboidAndUnknownVisibility) {
    ann::Space space{1, ann::SpaceKind::physical, {}, {}, geo::Frame{1}};
    const ann::Attachment shape{7, {4, 5}, 9, space, geo::Cuboid{{0, 0, 2}, {2, 4, 6}}};
    const Label label{{10, 2}, shape, 2};
    const auto result = label_pose(label, geo::Pose({1}, {2}, {}, {3, 0, 0}));
    EXPECT_EQ(std::get<geo::Cuboid>(*result.geometry).center, (geo::Point3{3, 0, 2}));
    EXPECT_EQ(std::get<geo::Cuboid>(shape.geometry).center.x, 0);
    EXPECT_FALSE(result.evidence.visibility);
    EXPECT_THROW((void)label_pose(label, geo::Pose({3}, {2})), std::invalid_argument);
}

TEST(Labels3D, SparseFaceIDsNeverMatchAcrossSources) {
    ann::Attachment shape{
        7, {4, 5}, 9, {1}, ann::Selection{ann::Element::face, {1, 90, UINT64_MAX}}};
    const Label label{{10, 2}, shape, 2};
    const std::array<uint64_t, 3> kept{0, 90, UINT64_MAX};
    const auto result = label_selection(label, {10, 2}, kept);
    EXPECT_EQ(result.evidence.visibility, 2. / 3.);
    EXPECT_EQ(std::get<ann::Selection>(*result.geometry).ids,
              (std::vector<uint64_t>{90, UINT64_MAX}));
    EXPECT_THROW((void)label_selection(label, {11, 2}, kept), std::invalid_argument);
}

} // namespace didpix::pipe
