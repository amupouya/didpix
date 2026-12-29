#include <didpix/media/volume.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

TEST(Volume, PhysicalGridChannelsAndOwnership) {
    GridInfo info{{1, 2, UINT64_MAX}, {17, .001, geo::Hand::left},
                  {2, 1, 2},          {10, 20, 30},
                  {2, 4, 7},          {0, 0, 0, 1}};
    tensor::Tensor values(tensor::DType::u8, {2, 1, 2, 3}, 12);
    values.write().flat()[11] = std::byte{91};
    auto bytes = encode_volume(VolumeFile(info, std::move(values)));
    auto decoded = read_volume(io::Reader(bytes));
    auto moved = std::move(decoded);
    auto &v = moved.view();
    EXPECT_EQ(v.source(), info.source);
    EXPECT_EQ(v.frame(), info.frame);
    EXPECT_EQ(v.grid().center({1, 0, 1}), (geo::Point3{7, 18, 40.5}));
    auto section = v.section(geo::Axis::z, 1);
    ASSERT_TRUE(section.values);
    EXPECT_EQ(section.values->flat()[5], std::byte{91});
    EXPECT_THROW((void)read_volume(io::Reader(bytes), {.decoded = 32}), std::length_error);
}

TEST(Volume, UnknownIsNotFree) {
    mask::Shape s{3, 1, 1};
    GridInfo info{{}, {1}, {3, 1, 1}, {}, {1, 1, 1}};
    scene::Occupancy o{mask::Runs(s, {{0, 0, 0, 2}}), mask::Runs(s, {{0, 0, 1, 2}})};
    auto b = encode_volume(VolumeFile(info, {}, std::move(o)));
    auto f = read_volume(io::Reader(b));
    EXPECT_FALSE(f.values());
    EXPECT_EQ(f.view().state({0, 0, 0}), scene::State::free);
    EXPECT_EQ(f.view().state({1, 0, 0}), scene::State::occupied);
    EXPECT_EQ(f.view().state({2, 0, 0}), scene::State::unknown);
    scene::Occupancy empty{mask::Runs(s), mask::Runs(s)};
    auto blank = encode_volume(VolumeFile(info, {}, std::move(empty)));
    auto unknown = read_volume(io::Reader(blank));
    EXPECT_EQ(unknown.view().state({0, 0, 0}), scene::State::unknown);
}

TEST(Volume, RejectMismatchedShapeAndContradictoryEvidence) {
    GridInfo info{{}, {1}, {2, 2, 1}, {}, {1, 1, 1}};
    EXPECT_THROW(VolumeFile(info, tensor::Tensor(tensor::DType::u8, {2, 2, 1}, 4)),
                 std::invalid_argument);
    mask::Shape s{2, 2, 1};
    scene::Occupancy o{mask::Runs(s), mask::Runs(s, {{0, 1, 0, 1}})};
    EXPECT_THROW(VolumeFile(info, {}, std::move(o)), std::invalid_argument);
}

} // namespace didpix::media
