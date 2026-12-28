#include <didpix/tensor/slice.hpp>
#include <gtest/gtest.h>
#include <limits>

namespace {

using namespace didpix::tensor;

TEST(Slice, NegativeBoundsAndEmptyAxes) {
    Layout a({2, 7});
    auto r = slice(a, -1, {-2, 0, -2});
    EXPECT_EQ(r.shape(), (Shape{2, 3}));
    EXPECT_EQ(r.offset(Shape{1, 2}), 8u);
    EXPECT_EQ(slice(a, 1, {{}, -1, -1}).size(), 0u);
    EXPECT_EQ(slice(a, 1, {-100, 100, 2}).size(), 8u);
    EXPECT_EQ(flip(a, 1).offset(Shape{1, 6}), 7u);
    EXPECT_EQ(flip(Layout({0}), 0).size(), 0u);
    EXPECT_EQ(slice(a, 1, {{}, {}, std::numeric_limits<std::ptrdiff_t>::min()}).size(), 2u);
    EXPECT_THROW((void)slice(a, 0, {0, 1, 0}), std::invalid_argument);
    EXPECT_THROW((void)select(a, 0, -3), std::out_of_range);
}

TEST(Slice, ChannelFirstAndSelection) {
    Layout a({2, 5, 7, 3});
    auto c = permute(a, Strides{0, -1, 1, 2});
    EXPECT_EQ(c.shape(), (Shape{2, 3, 5, 7}));
    auto plane = select(c, 1, -1);
    for (unsigned b = 0; b < 2; ++b) {
        for (unsigned y = 0; y < 5; ++y) {
            for (unsigned x = 0; x < 7; ++x) {
                EXPECT_EQ(plane.offset(Shape{b, y, x}), ((b * 5 + y) * 7 + x) * 3 + 2);
            }
        }
    }
    EXPECT_EQ(squeeze(expand(plane, -1)), plane);
    EXPECT_EQ(squeeze(expand(plane, 1), 1), plane);
    EXPECT_EQ(transpose(c).offset(Shape{1, 1, 5, 2}), ((5 + 2) * 7 + 5) * 3 + 1);
    EXPECT_THROW((void)permute(a, Strides{0, 1, 2, -2}), std::invalid_argument);
    EXPECT_THROW((void)squeeze(a, 0), std::invalid_argument);
}

TEST(Slice, BroadcastAndReshapeGroups) {
    auto b = broadcast(Layout({3}), {2, 4, 3});
    EXPECT_EQ(b.strides(), (Strides{0, 0, 1}));
    EXPECT_EQ(broadcast_shape({0, 1}, {1, 4}), (Shape{0, 4}));
    EXPECT_THROW((void)broadcast(b, {2, 3}), std::invalid_argument);
    auto v = reshape(b, {8, 3, 1});
    EXPECT_EQ(v.offset(Shape{6, 2, 0}), 2u);
    EXPECT_THROW((void)reshape(b, {24}), std::invalid_argument);
    auto a = reshape(Layout({2, 3, 4}, {30, 4, 1}, 2), {2, 2, 6});
    EXPECT_EQ(a.strides(), (Strides{30, 6, 1}));
    auto r = reshape(flip(Layout({12}), 0), {3, 4});
    EXPECT_EQ(r.offset(Shape{1, 2}), 5u);
    EXPECT_THROW((void)reshape(transpose(Layout({2, 3})), {6}), std::invalid_argument);
    EXPECT_EQ(reshape(Layout({0}), {4, 0, 1}).size(), 0u);
    EXPECT_EQ(reshape(Layout({1}), {}).rank(), 0u);
}

} // namespace
