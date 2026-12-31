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

TEST(Cuda, ExternalRowsKeepTheirOwnerAndRespectReadOnlyAccess) {
    if (cuda_devices().empty()) {
        GTEST_SKIP();
    }
    CudaPool pool(0, 64);
    {
        auto owner = std::make_shared<CudaBuffer>(pool.allocate(DType::i32, {4, 2}));
        std::array<int32_t, 8> values{1, 2, 3, 4, 5, 6, 7, 8};
        View source(std::as_bytes(std::span(values)), DType::i32, Layout({4, 2}));
        ASSERT_EQ(owner->upload(source).bytes, 32u);
        auto input =
            CudaBuffer::borrow({0, owner->address(), 32, owner}, DType::i32, {4, 2}, nullptr);
        auto middle = owner->rows(1, 2);
        auto target =
            CudaBuffer::borrow({0, middle.address(), 16, owner, true}, DType::i32, {2, 2}, nullptr);
        EXPECT_EQ(target.address(), middle.address());
        EXPECT_THROW((void)input.upload(source), std::invalid_argument);
        EXPECT_THROW((void)input.rows(0, 2).copy_to(target), std::invalid_argument);
        EXPECT_THROW((void)target.copy_to(input.rows(2, 2)), std::invalid_argument);
        EXPECT_EQ(pool.used(), 32u);
        owner.reset();
        auto last = input.rows(3, 1);
        EXPECT_FALSE(last.writable());
        EXPECT_EQ(last.copy_to(target.rows(0, 1)).bytes, 8u);
        std::array<int32_t, 4> result{};
        ASSERT_EQ(
            target.download({std::as_writable_bytes(std::span(result)), DType::i32, Layout({2, 2})})
                .bytes,
            16u);
        EXPECT_EQ(result, (std::array<int32_t, 4>{7, 8, 5, 6}));
    }
    EXPECT_EQ(pool.used(), 0u);
}

TEST(Cuda, RejectUnpinnedMisalignedOrExcessExternalRanges) {
    if (cuda_devices().empty()) {
        GTEST_SKIP();
    }
    CudaPool pool(0, 64);
    auto owner = std::make_shared<CudaBuffer>(pool.allocate(DType::f32, {4}));
    auto address = static_cast<std::byte *>(owner->address());
    auto borrow = [](ExternalCuda region) {
        return CudaBuffer::borrow(std::move(region), DType::f32, {4}, nullptr);
    };
    EXPECT_THROW((void)borrow({0, address, 16, {}}), std::invalid_argument);
    EXPECT_THROW((void)borrow({0, address + 1, 16, owner}), std::invalid_argument);
    EXPECT_THROW((void)borrow({1, address, 16, owner}), std::invalid_argument);
    EXPECT_THROW((void)borrow({0, address, 15, owner}), std::length_error);
    EXPECT_THROW((void)borrow({0, address, SIZE_MAX, owner}), std::invalid_argument);
}
} // namespace didpix::tensor
