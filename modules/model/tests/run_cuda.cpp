#include <didpix/model/run.hpp>
#include <gtest/gtest.h>
#include <algorithm>
#include <array>

namespace didpix::model {
namespace {
using tensor::DType;

Artifact fixture(const char *file) {
    return Artifact(
        io::Reader(io::File(std::filesystem::path(__FILE__).parent_path() / "models" / file)));
}

class CudaInference : public testing::Test {
protected:
    void SetUp() override {
        try {
            gpu = onnx_cuda({.arena_bytes = 128u << 20, .io_bytes = 128});
        } catch (const std::out_of_range &) {
            GTEST_SKIP() << "No visible CUDA device";
        }
        ASSERT_TRUE(gpu);
    }

    std::optional<Backend> gpu;
};

TEST_F(CudaInference, SpatialConvolutionMatchesCpuAndHandComputedValues) {
    auto artifact = fixture("conv.onnx");
    Graph graph(artifact);
    const std::array<float, 9> x{1, 2, 3, 4, 5, 6, 7, 8, 9};
    // Cross-correlation with the 2x2 kernel [[1,0],[-1,2]].
    const std::array<float, 4> expected{7, 9, 13, 15};
    const std::array inputs{
        Input{"x", {std::as_bytes(std::span(x)), DType::f32, tensor::Layout({1, 1, 3, 3})}}};
    auto cpu = onnx_cpu();
    for (const auto *backend : {&*cpu, &*gpu}) {
        Session worker(*backend, graph, artifact, {{"y", "raw"}});
        const auto result = run(worker, inputs);
        EXPECT_TRUE(std::ranges::equal(result.outputs.at(0).read().flat(),
                                       std::as_bytes(std::span(expected))));
    }
}

TEST_F(CudaInference, HalfPrecisionConvolutionUsesBinary16Storage) {
    auto artifact = fixture("conv16.onnx");
    Session worker(*gpu, Graph(artifact), artifact, {{"y", "raw"}});
    // Exact binary16 encodings of integers 1..9 and the four kernel sums.
    const std::array<uint16_t, 9> x{0x3c00, 0x4000, 0x4200, 0x4400, 0x4500,
                                    0x4600, 0x4700, 0x4800, 0x4880};
    const std::array<uint16_t, 4> expected{0x4700, 0x4880, 0x4a80, 0x4b80};
    const std::array inputs{
        Input{"x", {std::as_bytes(std::span(x)), DType::f16, tensor::Layout({1, 1, 3, 3})}}};
    const auto result = run(worker, inputs);
    EXPECT_TRUE(
        std::ranges::equal(result.outputs.at(0).read().flat(), std::as_bytes(std::span(expected))));
}

TEST_F(CudaInference, PerAxisQuantizationRoundsAndSaturates) {
    auto artifact = fixture("quant.onnx");
    Session worker(*gpu, Graph(artifact), artifact, {{"q", "raw"}});
    const std::array<float, 6> data{1, 2, -10, 1000, 1.25f, 3};
    const std::array inputs{
        Input{"x", {std::as_bytes(std::span(data)), DType::f32, tensor::Layout({3, 2})}}};
    const std::array<uint8_t, 6> expected{3, 11, 0, 255, 3, 12};
    auto result = run(worker, inputs);
    EXPECT_TRUE(
        std::ranges::equal(result.outputs.at(0).read().flat(), std::as_bytes(std::span(expected))));
}

TEST_F(CudaInference, DynamicOutputUsesExplicitCallerCapacity) {
    auto artifact = fixture("nonzero.onnx");
    Session worker(*gpu, Graph(artifact), artifact, {{"indices", "raw"}});
    const std::array<float, 4> data{0, 7, 5, 0};
    const std::array inputs{
        Input{"x", {std::as_bytes(std::span(data)), DType::f32, tensor::Layout({2, 2})}}};
    EXPECT_THROW((void)run(worker, inputs), std::invalid_argument);
    std::array<int64_t, 4> indices{};
    const std::array outputs{Output{"indices",
                                    {},
                                    tensor::Writable{std::as_writable_bytes(std::span(indices)),
                                                     DType::i64, tensor::Layout({2, 2})}}};
    auto result = run(worker, inputs, outputs);
    EXPECT_EQ(result.owned_bytes, 0u);
    EXPECT_EQ(indices, (std::array<int64_t, 4>{0, 1, 1, 0}));
}
} // namespace
} // namespace didpix::model
