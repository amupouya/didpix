#include <didpix/model/backend.hpp>
#include <didpix/tensor/cuda.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
TEST(CudaBackend, RejectInvalidConfiguration) {
    EXPECT_THROW((void)onnx_cuda({.device = -1}), std::out_of_range);
    EXPECT_THROW((void)onnx_cuda({.arena_bytes = 0}), std::invalid_argument);
    EXPECT_THROW((void)onnx_cuda({.io_bytes = 0}), std::invalid_argument);
    const auto count = tensor::cuda_devices().size();
    EXPECT_THROW((void)onnx_cuda({.device = static_cast<int>(count)}), std::out_of_range);
}

TEST(CudaBackend, CompileVerifiedExternalWeightsAndReuseWorker) {
    if (tensor::cuda_devices().empty()) {
        GTEST_SKIP();
    }
    auto gpu = onnx_cuda({.arena_bytes = 128u << 20, .io_bytes = 40});
    ASSERT_TRUE(gpu);
    EXPECT_EQ(gpu->profile().device, "cuda:0");
    const auto path = std::filesystem::path(__FILE__).parent_path() / "models/external.onnx";
    Artifact artifact{io::Reader{io::File{path}}};
    const std::array<float, 3> weights{0, 2, -1};
    Files files;
    files.try_emplace("w.bin", io::Reader(std::as_bytes(std::span(weights))));
    auto worker =
        gpu->compile(Graph(artifact), artifact, {{"positive", "raw"}, {"y", "raw"}}, files);
    ASSERT_TRUE(worker->cuda());
    EXPECT_EQ(worker->cuda()->arena_bytes, 128u << 20);
    const std::array<float, 4> x{1, 2, -4, -1};
    const std::array<float, 2> bias{1, 1};
    std::array<float, 4> y{}, positive{};
    using tensor::DType;
    const tensor::Layout shape({2, 2});
    std::array inputs{
        tensor::View{std::as_bytes(std::span(x)), DType::f32, shape},
        tensor::View{std::as_bytes(std::span(bias)), DType::f32, tensor::Layout({2})}};
    std::array outputs{
        Destination{0, {std::as_writable_bytes(std::span(y)), DType::f32, shape}},
        Destination{1, {std::as_writable_bytes(std::span(positive)), DType::f32, shape}}};
    EXPECT_THROW(worker->execute(inputs, outputs, {}), std::length_error);
    worker->execute(inputs, std::span(outputs).first(1), {});
    worker->execute(inputs, std::span(outputs).last(1), {});
    EXPECT_EQ(y, (std::array<float, 4>{3, -1, -7, 2}));
    EXPECT_EQ(positive, (std::array<float, 4>{3, 0, 0, 2}));
}

TEST(CudaBackend, CpuOnlyScalerCannotFallBackSilently) {
    if (tensor::cuda_devices().empty()) {
        GTEST_SKIP();
    }
    auto gpu = onnx_cuda();
    const auto path = std::filesystem::path(__FILE__).parent_path() / "models/scaler.onnx";
    Artifact artifact{io::Reader{io::File{path}}};
    Graph graph(artifact);
    const Properties roles{{"y", "raw"}};
    ASSERT_NO_THROW((void)onnx_cpu()->compile(graph, artifact, roles));
    EXPECT_THROW((void)gpu->compile(graph, artifact, roles), std::runtime_error);
    auto mixed = onnx_cuda({.allow_cpu = true});
    ASSERT_TRUE(mixed);
    EXPECT_EQ(mixed->profile().device, "cuda:0+cpu");
    const auto worker = mixed->compile(graph, artifact, roles);
    ASSERT_TRUE(worker->cuda());
    EXPECT_TRUE(worker->cuda()->allow_cpu);
}
} // namespace didpix::model
