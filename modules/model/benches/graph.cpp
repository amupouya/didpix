#include "check.hpp"
#include <didpix/model/graph.hpp>
#include "onnx_fixture.hpp"

namespace didpix::model {
namespace {
void ParseGraph(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const bench::OnnxFixture fixture;
    const Artifact bytes{io::Reader(io::File(fixture.path()))};
    if (bytes.digest() != fixture.digest()) {
        state.SkipWithError("Wrong ONNX fixture");
        return;
    }
    bench::measure(state, n * fixture.nodes(), [&] {
        for (unsigned i = 0; i < n; ++i) {
            const Graph graph(bytes);
            if (graph.info().nodes.size() != fixture.nodes() ||
                graph.info().weights.size() != (fixture.large ? 848u : 1u)) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ParseGraph)->Arg(1)->Arg(32);
} // namespace
} // namespace didpix::model
