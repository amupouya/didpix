#include "data.hpp"

namespace {
void SavedEvidenceReader(::benchmark::State &state) {
    auto text = bm::json({evidence(8192), {}, {"raw"}});
    didpix::bench::measure(state, 8192, [&] {
        auto r = bm::read(text);
        return r.experiment.workload.samples.size() == 8192 && r.experiment.runs.size() == 3;
    });
}

void RenderEvidence(::benchmark::State &state) {
    const size_t n = state.range(0);
    const bm::Report input{evidence(n), {}, {"raw"}};
    didpix::bench::measure(state, n, [&] {
        const auto page = bm::html(input);
        return page.find("Evidence raw") != page.npos && page.ends_with("</body></html>");
    });
}

BENCHMARK(RenderEvidence)->Arg(8192)->Arg(65536);

BENCHMARK(SavedEvidenceReader);
} // namespace
