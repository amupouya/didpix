#include <didpix/model/batch.hpp>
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

TEST(CudaBatch, BoundRowsBeforeRunningAndMatchCpuById) {
    std::optional<Backend> gpu;
    try {
        gpu = onnx_cuda({.io_bytes = 40});
    } catch (const std::out_of_range &) {
        GTEST_SKIP() << "No visible CUDA device";
    }
    ASSERT_TRUE(gpu);
    auto artifact = fixture("affine.onnx");
    Graph graph(artifact);
    const Properties roles{{"positive", "raw"}, {"y", "raw"}};
    Session cpu(*onnx_cpu(), graph, artifact, roles);
    // Shared bias costs 8 bytes. Each input/output row pair costs 16.
    Session worker(*gpu, graph, artifact, roles);
    const std::array<uint64_t, 5> ids{90, 1, 77, 5, 1000};
    const std::array<float, 10> x{1, 2, -4, -1, 3, 7, 0, 9, 4, 0};
    const std::array<float, 2> bias{1, 1};
    const std::array inputs{
        Input{"bias", {std::as_bytes(std::span(bias)), DType::f32, tensor::Layout({2})}},
        Input{"x", {std::as_bytes(std::span(x)), DType::f32, tensor::Layout({5, 2})}}};
    const std::array outputs{Output{"y"}};
    const auto reference = run(cpu, inputs, outputs);
    const auto values = reference.outputs.front().read().flat();
    EXPECT_THROW((void)run(worker, inputs, outputs), std::length_error);
    size_t seen = 0;
    const auto sink = [&](auto keys, Result &&result) {
        EXPECT_TRUE(std::ranges::equal(keys, std::span(ids).subspan(seen, keys.size())));
        EXPECT_TRUE(std::ranges::equal(result.outputs.at(0).read().flat(),
                                       values.subspan(seen * 8, keys.size() * 8)));
        EXPECT_LE(result.input_bytes + result.output_bytes, 40u);
        seen += keys.size();
    };
    const Batch spec{{"x"}, 32, {"y"}};
    const auto progress = batch(worker, inputs, ids, spec, sink);
    EXPECT_EQ(progress.calls, 3u);
    EXPECT_EQ(seen, 5u);
    EXPECT_EQ(worker.history().inferences, 3u);
    Session tiny(*onnx_cuda({.io_bytes = 23}), graph, artifact, roles);
    EXPECT_THROW((void)batch(tiny, inputs, ids, spec, sink), std::length_error);
    EXPECT_EQ(tiny.history().inferences, 0u);
}

} // namespace
} // namespace didpix::model
