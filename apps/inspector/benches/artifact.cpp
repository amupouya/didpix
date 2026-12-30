#include "check.hpp"
#include <didpix/apps/inspector/artifact.hpp>
#include "onnx_fixture.hpp"

namespace didpix::apps::inspector {
namespace {
void DecodeSnapshots(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const bench::OnnxFixture fixture;
    const model::Artifact source{io::Reader(io::File(fixture.path()))};
    const auto digest = fixture.digest();
    bench::measure(state, n * source.bytes().size(), [&] {
        for (unsigned i = 0; i < n; ++i) {
            Artifact a{io::Reader(source.bytes())};
            if (a.digest() != digest || a.info().nodes.size() != fixture.nodes()) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(DecodeSnapshots)->Arg(1)->Arg(64);
} // namespace
} // namespace didpix::apps::inspector
