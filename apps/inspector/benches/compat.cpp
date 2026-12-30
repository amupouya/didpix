#include "check.hpp"
#include <didpix/apps/inspector/compat.hpp>
#include "onnx_fixture.hpp"

namespace didpix::apps::inspector {
namespace {
void AssessRuntime(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Artifact a{io::Reader(io::File(bench::onnx_path("affine.onnx")))};
    const model::Profile cpu{"example", "2", "cpu", 10, {{"", 17}}, {tensor::DType::f32}};
    const Meaning roles[]{{"positive", "raw"}, {"y", "scores", "NC"}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            Assessment assessment(a, cpu, {roles});
            if (!assessment.ready() || assessment.mapping().roles.size() != 2) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(AssessRuntime)->Arg(4096)->Arg(32768);
} // namespace
} // namespace didpix::apps::inspector
