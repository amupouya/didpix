#include <didpix/tensor/size.hpp>
#include <gtest/gtest.h>
#include <array>
#include <limits>

namespace {

using namespace didpix::tensor;

TEST(Layout, CompactAndColumnMajor) {
    Layout a({2, 3, 4}), b({2, 3, 4}, Order::column);
    EXPECT_EQ(a.strides(), (Strides{12, 4, 1}));
    EXPECT_EQ(b.strides(), (Strides{1, 2, 6}));
    EXPECT_EQ(a.bytes(DType::bf16), 48u);
    EXPECT_EQ(b.bytes(DType::f64), 192u);
    EXPECT_TRUE(b.compact(Order::column));
    EXPECT_FALSE(b.compact());
    EXPECT_TRUE(Layout({2, 1, 3}, {3, -99, 1}).compact());
    EXPECT_EQ(a.offset(Shape{1, 1, 2}), 18u);
    EXPECT_EQ(b.offset(Shape{1, 1, 2}), 15u);
    EXPECT_EQ(Layout({2, 3}, {4, -1}, 2).offset(Shape{1, 2}), 4u);
}

TEST(Layout, ScalarsEmptyAndOverflow) {
    constexpr auto m = std::numeric_limits<std::size_t>::max();
    EXPECT_EQ(Layout({}).size(), 1u);
    EXPECT_EQ(Layout({m, m, 0}).size(), 0u);
    EXPECT_THROW((void)Layout({m, 2}), std::overflow_error);
    EXPECT_THROW((void)Layout({m}).bytes(DType::f32), std::overflow_error);
    EXPECT_THROW((void)Layout(Shape(max_rank + 1, 1)), std::length_error);
    EXPECT_THROW((void)Layout({1, 2}, Strides{1}), std::invalid_argument);
    EXPECT_THROW((void)Layout({0}).offset(Shape{0}), std::out_of_range);
    EXPECT_THROW((void)width(static_cast<DType>(255)), std::invalid_argument);
    EXPECT_THROW((void)Layout({2}, Strides{-1}).offset(Shape{1}), std::out_of_range);
}

TEST(Layout, DynamicDimensions) {
    std::int64_t dims[]{-1, 3, 4};
    EXPECT_TRUE(matches(Shape{2, 3, 4}, dims));
    EXPECT_FALSE(matches(Shape{2, 4, 3}, dims));
    EXPECT_EQ(infer(dims, 24), (Shape{2, 3, 4}));
    EXPECT_EQ(infer(dims, 0), (Shape{0, 3, 4}));
    EXPECT_THROW((void)infer(dims, 25), std::invalid_argument);
    dims[2] = 0;
    EXPECT_THROW((void)infer(dims, 0), std::invalid_argument);
    dims[2] = -1;
    EXPECT_THROW((void)infer(dims, 24), std::invalid_argument);
    dims[2] = -2;
    EXPECT_THROW((void)matches(Shape{1}, dims), std::invalid_argument);
    EXPECT_EQ(axis(-2, 3), 1u);
    EXPECT_THROW((void)axis(-4, 3), std::out_of_range);
    EXPECT_THROW((void)axis(0, 0), std::out_of_range);
}

TEST(Layout, CompactPayloadWithoutStrideStorage) {
    EXPECT_EQ(compact_size({}).bytes(DType::f32), 4u);
    EXPECT_EQ(compact_size(Shape{8, 3, 320, 512}).bytes(DType::f16), 7864320u);
    EXPECT_EQ(compact_size(Shape{SIZE_MAX, SIZE_MAX, 0}).elements, 0u);
    EXPECT_THROW((void)compact_size(Shape{SIZE_MAX, 2}), std::overflow_error);
    EXPECT_THROW((void)compact_size(Shape(65, 1)), std::length_error);
    EXPECT_THROW((void)compact_size(Shape{1}, Order(123)), std::invalid_argument);
    EXPECT_THROW((void)compact_size({}).bytes(DType(123)), std::invalid_argument);
    EXPECT_THROW((void)compact_size(Shape{SIZE_MAX}).bytes(DType::f32), std::overflow_error);
    if constexpr (SIZE_MAX > PTRDIFF_MAX) {
        const Shape row{1, SIZE_MAX}, column{SIZE_MAX, 1};
        EXPECT_THROW((void)compact_size(row), std::overflow_error);
        EXPECT_THROW((void)compact_size(column, Order::column), std::overflow_error);
        EXPECT_EQ(compact_size(column).elements, SIZE_MAX);
        EXPECT_EQ(compact_size(row, Order::column).elements, SIZE_MAX);
        EXPECT_THROW((void)Layout(row), std::overflow_error);
    }
}

} // namespace
