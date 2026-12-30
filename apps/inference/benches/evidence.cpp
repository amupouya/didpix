#include "check.hpp"
#include <didpix/apps/inference/evidence.hpp>
#include "sequence.hpp"

namespace didpix::apps::inference {
namespace {
void RecordEvidence(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const auto source = fixture::sequence(n);
    std::vector<Pin> pins;
    for (auto key : source.keys) {
        pins.push_back({key, {1, 2, 3, 4, 5, 6, 7, 8}, "model"});
    }
    bench::measure(state, n, [&] {
        // Include the owned delivery snapshot that a retaining host needs.
        const Evidence recorded(source, pins);
        return recorded.size() == n && recorded.pin(n - 1).key.ordinal == n - 1 &&
               recorded.decision(n - 1).selection.kept.size() == 1;
    });
}

BENCHMARK(RecordEvidence)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::inference
