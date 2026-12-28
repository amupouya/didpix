#include <didpix/scene/volume.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::scene {

TEST(Volume, PhysicalSectionsPreserveStridesAndChannels) {
    geo::Grid3 grid({3, 2, 2}, {10, 20, 30}, {2, 3, 7});
    std::array<std::byte, 24> data{};
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = std::byte(i);
    }
    tensor::View view(data, tensor::DType::u8, tensor::Layout({2, 2, 3, 2}));
    Volume v({1, 2, 3}, {4}, grid, view);
    auto x = v.section(geo::Axis::x, 1);
    EXPECT_EQ(x.geometry.origin, (geo::Point3{13, 21.5, 33.5}));
    EXPECT_EQ(x.geometry.row, (geo::Vec3{0, 0, 7}));
    EXPECT_EQ(x.geometry.column, (geo::Vec3{0, 3, 0}));
    ASSERT_TRUE(x.values);
    EXPECT_EQ(x.values->at(std::array<std::size_t, 3>{1, 0, 1}).data(), data.data() + 15);
    auto z = v.section(geo::Axis::z, 1);
    EXPECT_EQ(z.values->flat().data(), data.data() + 12);
    EXPECT_THROW((void)v.section(geo::Axis::y, 2), std::out_of_range);
}

TEST(Volume, SparseThreeStateSectionsAcrossAllAxes) {
    geo::Grid3 grid({3, 2, 2}, {}, {1, 1, 1});
    mask::Shape shape{3, 2, 2};
    Occupancy o{mask::Runs(shape, {{0, 0, 0, 2}, {0, 1, 0, 3}, {1, 0, 1, 3}}),
                mask::Runs(shape, {{0, 0, 1, 2}, {1, 0, 2, 3}})};
    Volume v({}, {1}, grid, {}, o);
    using enum State;
    std::array<State, 6> out;
    v.states(geo::Axis::z, 0, out);
    EXPECT_EQ(out, (std::array<State, 6>{free, occupied, unknown, free, free, free}));
    v.states(geo::Axis::y, 0, out);
    EXPECT_EQ(out, (std::array<State, 6>{free, occupied, unknown, unknown, free, occupied}));
    std::array<State, 4> section;
    v.states(geo::Axis::x, 1, section);
    EXPECT_EQ(section, (std::array<State, 4>{occupied, free, free, unknown}));
    EXPECT_EQ(v.state({2, 0, 1}), occupied);
    EXPECT_EQ(v.state({1, 1, 1}), unknown);
    EXPECT_FALSE(v.section(geo::Axis::x, 0).values);
    EXPECT_THROW(Volume({}, {1}, grid, {}, Occupancy{mask::Runs(shape), o.occupied}),
                 std::invalid_argument);
}

TEST(Volume, LinearFieldAndUnknownSupport) {
    std::array<float, 8> data{0, 2, 4, 6, 8, 10, 12, 14};
    geo::Grid3 grid({2, 2, 2}, {}, {2, 4, 6});
    tensor::View view(std::as_bytes(std::span(data)), tensor::DType::f32,
                      tensor::Layout({2, 2, 2}));
    std::array<geo::Point3, 3> points{{{2, 4, 6}, {1, 2, 3}, {4, 4, 6}}};
    std::array<std::optional<double>, 3> out;
    Volume v({}, {1}, grid, view);
    v.sample(points, 0, Sampling::linear, out);
    EXPECT_EQ(out[0], 7);
    EXPECT_EQ(out[1], 0);
    EXPECT_FALSE(out[2]);
    v.sample(points, 0, Sampling::nearest, out);
    EXPECT_EQ(out[0], 14);
    mask::Shape shape{2, 2, 2};
    Volume partial({}, {1}, grid, view,
                   Occupancy{mask::Runs(shape, {{0, 0, 0, 1}}), mask::Runs(shape)});
    partial.sample(points, 0, Sampling::linear, out);
    EXPECT_FALSE(out[0]);
    EXPECT_EQ(out[1], 0);
    EXPECT_THROW(v.sample(points, 1, Sampling::linear, out), std::out_of_range);
}

TEST(Volume, SparseHugeGridDoesNotRequireDenseStorage) {
    mask::Shape shape{1000000, 1000000, 2};
    geo::Grid3 grid({shape.width, shape.height, shape.depth}, {}, {1, 1, 1});
    mask::Runs one(shape, {{1, 999999, 999999, 1000000}});
    Volume v({}, {1}, grid, {}, Occupancy{one, one});
    EXPECT_EQ(v.state({999999, 999999, 1}), State::occupied);
    EXPECT_EQ(v.state({0, 0, 0}), State::unknown);
}

} // namespace didpix::scene
