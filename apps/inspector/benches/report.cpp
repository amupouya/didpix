#include "check.hpp"
#include <didpix/apps/inspector/report.hpp>
#include "onnx_fixture.hpp"

namespace didpix::apps::inspector {
namespace {
void InspectOffline(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const bench::OnnxFixture fixture;
    const Artifact model{io::Reader(io::File(fixture.path()))};
    if (model.digest() != fixture.digest()) {
        state.SkipWithError("Wrong ONNX fixture");
        return;
    }
    bench::measure(state, n * fixture.nodes(), [&] {
        for (unsigned i = 0; i < n; ++i) {
            const auto report = inspect(model);
            if (report.measurements.elements != fixture.elements() ||
                report.measurements.operators.size() != fixture.operators() ||
                report.interface.outputs.size() != (fixture.large ? 1u : 2u)) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(InspectOffline)->Arg(1)->Arg(256);
} // namespace
} // namespace didpix::apps::inspector
