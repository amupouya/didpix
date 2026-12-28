#include <didpix/tensor/device.hpp>
#include <gtest/gtest.h>
#include <array>
#include <cstring>

namespace {

using namespace didpix::tensor;

TEST(Device, HostTransferAndBoundedExternalRoutes) {
    std::array<std::uint16_t, 5> input{2, 4, 6, 8, 10}, output{};
    View a(std::as_bytes(std::span{input}), DType::u16, Layout({5}));
    Writable b(std::as_writable_bytes(std::span{output}), DType::u16, Layout({5}));
    auto cpu = transfer(a, b);
    EXPECT_EQ(cpu.calls, 0u);
    EXPECT_EQ(cpu.bytes, 10u);
    EXPECT_EQ(input, output);
    output.fill(0);
    std::array<std::array<std::byte, 16>, 2> buffers{};
    DeviceView d{{1, 0, 9, 2}, 16, DType::u16, {5}}, other{{1, 1, 9, 4}, 16, DType::u16, {5}};
    auto ptr = [&](Region r) {
        EXPECT_EQ(r.allocation, 9u);
        return buffers.at(r.index).data() + r.offset;
    };
    std::vector<std::size_t> batches;
    Backend backend = [&](Source s, Target t, std::size_t n) {
        const auto *from = s.index() ? ptr(std::get<Region>(s)) : std::get<0>(s).data();
        auto *to = t.index() ? ptr(std::get<Region>(t)) : std::get<0>(t).data();
        std::memcpy(to, from, n);
        batches.push_back(n);
    };
    auto upload = transfer(a, d, backend, 5);
    EXPECT_EQ(upload.calls, 3u);
    EXPECT_EQ(upload.bytes, 10u);
    EXPECT_EQ(batches, (std::vector<std::size_t>{4, 4, 2}));
    EXPECT_EQ(std::memcmp(buffers[0].data() + 2, input.data(), 10), 0);
    EXPECT_EQ(transfer(d, other, backend, 16).calls, 1u);
    EXPECT_EQ(std::memcmp(buffers[1].data() + 4, input.data(), 10), 0);
    EXPECT_EQ(transfer(other, b, backend, 6).calls, 2u);
    EXPECT_EQ(output, input);
    EXPECT_EQ(buffers[1][3], std::byte{});
    EXPECT_EQ(buffers[1][14], std::byte{});
}

TEST(Device, MetadataValidatedBeforeTransfer) {
    DeviceView src{{1, 0, 2, 0}, 32, DType::f32, {2}}, dst = src;
    Backend fail = [](Source, Target, std::size_t) { FAIL(); };
    EXPECT_THROW((void)transfer(src, dst, fail, 8), std::invalid_argument);
    dst.region.offset = 8;
    EXPECT_THROW((void)transfer(src, dst, {}, 8), std::invalid_argument);
    EXPECT_THROW((void)transfer(src, dst, fail, 3), std::length_error);
    dst.read_only = true;
    EXPECT_THROW((void)transfer(src, dst, fail, 8), std::invalid_argument);
    dst.read_only = false;
    dst.region.offset = 29;
    EXPECT_THROW((void)transfer(src, dst, fail, 8), std::length_error);
    dst.region.offset = 9;
    EXPECT_THROW((void)transfer(src, dst, fail, 8), std::invalid_argument);
    dst.region.offset = 8;
    dst.shape = {1, 2};
    EXPECT_THROW((void)transfer(src, dst, fail, 8), std::invalid_argument);
    Tensor host(DType::f32, {2}, 8);
    auto view = host.read().rebind(Layout({2}, Strides{-1}, 1));
    EXPECT_THROW((void)transfer(view, src, fail, 8), std::invalid_argument);
    dst.shape = src.shape = {0};
    EXPECT_EQ(transfer(src, dst, fail, 0).calls, 0u);
}

TEST(Device, StopAndBackendFailureAreVisible) {
    DeviceView a{{1, 0, 1}, 10, DType::u8, {10}}, b{{1, 0, 2}, 10, DType::u8, {10}};
    int calls = 0;
    std::stop_source stop;
    Backend cancel = [&](Source, Target, std::size_t) {
        ++calls;
        stop.request_stop();
    };
    EXPECT_THROW((void)transfer(a, b, cancel, 2, stop.get_token()), std::runtime_error);
    EXPECT_EQ(calls, 1);
    Backend error = [](Source, Target, std::size_t) {
        throw std::domain_error("Unsupported device");
    };
    EXPECT_THROW((void)transfer(a, b, error, 10), std::domain_error);
}

} // namespace
