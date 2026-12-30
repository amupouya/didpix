#include "check.hpp"
#include <didpix/apps/inspector/trial.hpp>
#include "onnx_fixture.hpp"
#include <array>
#include <cmath>

namespace didpix::apps::inspector {
namespace {
void SampleCpuOutputs(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto cpu = model::onnx_cpu();
    if (!cpu) {
        state.SkipWithError("ONNX Runtime CPU support is required");
        return;
    }
    const Artifact artifact{io::Reader(io::File(bench::onnx_path("affine.onnx")))};
    const Meaning roles[]{{"y", "response"}, {"positive", "raw"}};
    const Assessment assessment(artifact, cpu->profile(), {roles});
    model::Session session(*cpu, artifact.graph(), artifact.snapshot(), assessment.mapping().roles);
    std::vector<float> x(n * 2, 3);
    const std::array<float, 2> bias{2, 1};
    const model::Input inputs[]{
        {"x", {std::as_bytes(std::span(x)), tensor::DType::f32, tensor::Layout({n, 2})}},
        {"bias", {std::as_bytes(std::span(bias)), tensor::DType::f32, tensor::Layout({2})}}};
    bench::measure(state, n, [&] {
        auto r = trial(assessment, session, inputs);
        // [3,3] * [2,-1] + [2,1] = [8,-2], followed by ReLU.
        // The streaming mean rounds after each update. Check extrema and
        // sample counts exactly, with a tolerance only on the aggregate.
        if (r.samples.size() != 2 || r.output_bytes != n * 16) {
            return false;
        }
        const auto &raw = r.samples[0].stats;
        const auto &positive = r.samples[1].stats;
        return raw.finite == 2 * n && positive.finite == 2 * n && raw.minimum == -2 &&
               raw.maximum == 8 && positive.minimum == 0 && positive.maximum == 8 &&
               std::abs(raw.mean.value() - 3) < 1e-10L &&
               std::abs(positive.mean.value() - 4) < 1e-10L;
    });
}

BENCHMARK(SampleCpuOutputs)->Arg(4096)->Arg(262144)->UseRealTime();
} // namespace
} // namespace didpix::apps::inspector
