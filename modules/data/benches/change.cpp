#include "check.hpp"
#include <didpix/data/change.hpp>

namespace didpix::data {
namespace {
void PreviewQuarantine(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    Dataset base(Snapshot({{1, 7}}, rows, 256));
    std::vector<Write> edits;
    for (unsigned i = 0; i < n; i += 512) {
        auto r = rows[i];
        r.ref.revision = 2;
        r.quarantined = true;
        edits.push_back({r.ref.key, 1, r});
    }
    Proposal p{1, {1, 7}, {{1, 8}, {{1, 7}}}, edits};
    bench::measure(state, n, [&] {
        Preview out(base, p);
        return out.copies().shared == n / 512 && out.candidate().snapshot().at(n - 512).quarantined;
    });
}

BENCHMARK(PreviewQuarantine)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::data
