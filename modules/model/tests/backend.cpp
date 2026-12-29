#include <didpix/model/backend.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
Artifact fixture(const char *name = "affine.onnx") {
    return Artifact(
        io::Reader(io::File(std::filesystem::path(__FILE__).parent_path() / "models" / name)));
}
} // namespace

namespace {
const Properties roles{{"positive", "raw"}, {"y", "raw"}};
}

TEST(Backend, ValidateBeforeCallingCompiler) {
    int calls = 0;
    Backend backend({"test", "1", "cpu", 10, {{"", 17}}, {tensor::DType::f32}},
                    [&](const auto &, const auto &, const auto &, Options) {
                        ++calls;
                        return std::unique_ptr<Kernel>{};
                    });
    auto artifact = fixture();
    Graph graph(artifact);
    EXPECT_THROW((void)backend.compile(graph, artifact, {}), std::invalid_argument);
    EXPECT_THROW((void)backend.compile(graph, fixture("quant.onnx"), roles), std::invalid_argument);
    EXPECT_THROW((void)backend.compile(graph, artifact, roles, {}, {0}), std::invalid_argument);
    EXPECT_EQ(calls, 0);
    EXPECT_THROW((void)backend.compile(graph, artifact, roles), std::runtime_error);
    EXPECT_EQ(calls, 1);
}

TEST(Backend, CpuConsumesInlineAndExplicitExternalWeights) {
    auto cpu = onnx_cpu();
    if (!cpu) {
        GTEST_SKIP();
    }
    for (auto file : {"affine.onnx", "external.onnx"}) {
        std::unique_ptr<Kernel> kernel;
        {
            auto artifact = fixture(file);
            Graph graph(artifact);
            Files files;
            if (!graph.info().manifest.empty()) {
                EXPECT_THROW((void)cpu->compile(graph, artifact, roles), std::invalid_argument);
                const std::array<float, 3> weights{0, 2, -1};
                files.try_emplace("w.bin", io::Reader(std::as_bytes(std::span(weights))));
            }
            kernel = cpu->compile(graph, artifact, roles, files);
        }
        using tensor::DType;
        const std::array<float, 4> x{1, 2, -4, -1};
        const std::array<float, 2> b{1, 1};
        std::array<float, 4> y{}, positive{};
        const tensor::Layout shape({2, 2});
        std::array inputs{
            tensor::View{std::as_bytes(std::span(x)), DType::f32, shape},
            tensor::View{std::as_bytes(std::span(b)), DType::f32, tensor::Layout({2})}};
        std::array outputs{
            Destination{1, {std::as_writable_bytes(std::span(positive)), DType::f32, shape}},
            Destination{0, {std::as_writable_bytes(std::span(y)), DType::f32, shape}}};
        kernel->execute(inputs, outputs, {});
        EXPECT_EQ(y, (std::array<float, 4>{3, -1, -7, 2}));
        EXPECT_EQ(positive, (std::array<float, 4>{3, 0, 0, 2}));
    }
}
} // namespace didpix::model
