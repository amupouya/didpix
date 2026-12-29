#include <didpix/tensor/cuda.hpp>
#include <gtest/gtest.h>
#include <array>

namespace didpix::tensor {

TEST(Cuda, ViewsPinTheAllocationAndShareTheBudget) {
    if (cuda_devices().empty()) {
        GTEST_SKIP();
    }
    CudaPool pool(0, 32);
    {
        auto rows = pool.allocate(DType::f32, {4, 2}).rows(1, 2);
        EXPECT_EQ(rows.bytes(), 16u);
        EXPECT_EQ(pool.used(), 32u);
        EXPECT_THROW((void)pool.allocate(DType::u8, {1}), std::length_error);
        EXPECT_THROW((void)rows.rows(1, 2), std::out_of_range);
        EXPECT_THROW((void)rows.copy_to(rows), std::invalid_argument);
    }
    EXPECT_EQ(pool.used(), 0u);
    auto empty = pool.allocate(DType::f32, {0, 2});
    EXPECT_EQ(empty.bytes(), 0u);
    EXPECT_THROW((void)CudaPool(-1, 42), std::out_of_range);
}

TEST(Cuda, UploadWindowDeviceCopyAndDownloadUseWholeElements) {
    if (cuda_devices().empty()) {
        GTEST_SKIP();
    }
    CudaPool pool(0, 64);
    auto src = pool.allocate(DType::i32, {4, 2});
    std::array<int32_t, 8> data{12, -3, 7, 5, 21, 11, 81, -5};
    View input(std::as_bytes(std::span(data)), DType::i32, Layout({4, 2}));
    auto up = src.upload(input, 9);
    EXPECT_EQ(up.bytes, 32u);
    EXPECT_EQ(up.calls, 4u);
    auto dest = pool.allocate(DType::i32, {2, 2});
    EXPECT_EQ(src.rows(1, 2).copy_to(dest, 4).calls, 4u);
    std::array<int32_t, 4> result{};
    Writable output(std::as_writable_bytes(std::span(result)), DType::i32, Layout({2, 2}));
    EXPECT_EQ(dest.download(output, 8).calls, 2u);
    EXPECT_EQ(result, (std::array<int32_t, 4>{7, 5, 21, 11}));
    EXPECT_THROW((void)src.download(output), std::invalid_argument);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)dest.download(output, 8, stop.get_token()), std::runtime_error);
}
} // namespace didpix::tensor
