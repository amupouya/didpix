#include "data.hpp"

namespace {
void SavedEvidenceReader(::benchmark::State &state) {
    auto text = bm::json({evidence(8192), {}, {"raw"}});
    didpix::bench::measure(state, 8192, [&] {
        auto r = bm::read(text);
        return r.experiment.workload.samples.size() == 8192 && r.experiment.runs.size() == 3;
    });
}

BENCHMARK(SavedEvidenceReader);
} // namespace
