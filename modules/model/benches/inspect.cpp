#include "check.hpp"
#include <didpix/model/inspect.hpp>
#include "onnx_fixture.hpp"

namespace didpix::model {
namespace {
void InspectPreparedGraph(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const bench::OnnxFixture fixture;
    const Artifact bytes{io::Reader(io::File(fixture.path()))};
    const Graph graph(bytes);
    if (bytes.digest() != fixture.digest()) {
        state.SkipWithError("Wrong ONNX fixture");
        return;
    }
    bench::measure(state, n * fixture.nodes(), [&] {
        for (unsigned i = 0; i < n; ++i) {
            const auto r = inspect(graph);
            if (r.elements != fixture.elements() || r.operators.size() != fixture.operators()) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(InspectPreparedGraph)->Arg(1)->Arg(256);
} // namespace
} // namespace didpix::model
