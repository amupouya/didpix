#include "check.hpp"
#include <didpix/model/meta.hpp>
#include "onnx_fixture.hpp"

namespace didpix::model {
namespace {
void SnapshotArtifacts(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const bench::OnnxFixture fixture;
    const Artifact original{io::Reader(io::File(fixture.path()))};
    const auto digest = fixture.digest();
    bench::measure(state, n * original.bytes().size(), [&] {
        for (unsigned i = 0; i < n; ++i) {
            const Artifact snapshot{io::Reader(original.bytes())};
            if (snapshot.digest() != digest) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SnapshotArtifacts)->Arg(64)->Arg(512);
} // namespace
} // namespace didpix::model
