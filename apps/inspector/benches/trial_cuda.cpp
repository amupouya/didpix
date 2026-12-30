#include "check.hpp"
#include <didpix/apps/inspector/trial.hpp>
#include "onnx_fixture.hpp"
#include <array>

namespace didpix::apps::inspector {
namespace {
void SampleCudaConvolutions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto gpu = model::onnx_cuda({.arena_bytes = 128u << 20});
    if (!gpu) {
        state.SkipWithError("ONNX Runtime CUDA support is required");
        return;
    }
    const Artifact artifact{io::Reader(io::File(bench::onnx_path("conv.onnx")))};
    const Meaning roles[]{{"y", "raw"}};
    const Assessment assessment(artifact, gpu->profile(), {roles});
    model::Session session(*gpu, artifact.graph(), artifact.snapshot(), assessment.mapping().roles);
    const std::array<float, 9> x{1, 2, 3, 4, 5, 6, 7, 8, 9};
    const model::Input inputs[]{
        {"x", {std::as_bytes(std::span(x)), tensor::DType::f32, tensor::Layout({1, 1, 3, 3})}}};
    const std::vector<long double> expected{7, 9, 13, 15};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto r = trial(assessment, session, inputs);
            if (!r.identity.cuda || r.samples.size() != 1 || r.samples[0].prefix != expected) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SampleCudaConvolutions)->Arg(1024)->Arg(8192)->UseRealTime();
} // namespace
} // namespace didpix::apps::inspector
