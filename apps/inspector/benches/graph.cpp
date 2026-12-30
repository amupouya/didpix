#include "check.hpp"
#include <didpix/apps/inspector/graph.hpp>
#include "onnx_fixture.hpp"

namespace didpix::apps::inspector {
namespace {
void TraceOutput(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const bench::OnnxFixture fixture;
    const model::Graph graph{model::Artifact(io::Reader(io::File(fixture.path())))};
    const auto name = fixture.large ? "fc6_1" : "positive";
    bench::measure(state, n * fixture.nodes(), [&] {
        for (unsigned i = 0; i < n; ++i) {
            const auto path = route(graph, name);
            if (path.incomplete || path.nodes.size() != fixture.nodes() ||
                path.inputs.size() != (fixture.large ? 1u : 2u) ||
                path.weights.size() != (fixture.large ? 848u : 1u)) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(TraceOutput)->Arg(1)->Arg(128);
} // namespace
} // namespace didpix::apps::inspector
