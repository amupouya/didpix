#include <didpix/apps/explorer/preview.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::explorer {

TEST(Cloud, VisibleVoxelRetainsOriginalPointAndAllContributorIdentities) {
    scene::Attributes attrs({1, 3, 7}, 3, {}, {99, 31, 42});
    decltype(scene::Point::position) points[]{{0.1, 0, 0}, {1.2, 0, 0}, {1.1, 0, 0}};
    scene::Sweep sweep{points, attrs, {{1}, {2}}};
    scene::Preview prepared({&sweep, 1}, {{2, 1, 1}, {}, {1, 1, 1}}, 3);
    data::Slot slot{.role = 2,
                    .modality = data::Modality::cloud,
                    .state = data::Availability::available,
                    .source = attrs.source()};
    data::Sample row{.ref = {{1, 8}, 1}, .slots = {&slot, 1}};
    auto link = linked(page(data::Snapshot({{1, 1}}, {&row, 1})), 0);
    std::size_t visible[]{1};
    auto result = cloud(link, prepared, visible);
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result.front().contributors, 2u);
    EXPECT_EQ(result.front().representative.voxel, 1u);
    EXPECT_EQ(result.front().representative.ref.index, 31u);
    EXPECT_EQ(prepared.members(result.front().group)[1].ref.index, 42u);
    EXPECT_THROW((void)cloud(link, prepared, visible, {.rows = 1}), std::length_error);
    link.views.front().slot.source->sample++;
    EXPECT_THROW((void)cloud(link, prepared, visible), std::invalid_argument);
}

} // namespace didpix::apps::explorer
