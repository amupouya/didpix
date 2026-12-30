#include "check.hpp"
#include <didpix/apps/cleaner/quarantine.hpp>

namespace didpix::apps::cleaner {
namespace {
void PreviewQuarantineBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Sample> rows(n);
    std::vector<Copy> copies;
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 4};
        copies.push_back({rows[i].ref, 9, {}, true});
    }
    data::Dataset base(data::Snapshot({{1, 8}}, rows));
    Approval approval{2, {1, 8}, {{1, 9}, {{1, 8}}}};
    bench::measure(state, n, [&] {
        auto r = quarantine(base, approval, copies);
        return r.candidate().snapshot().at(n - 1).quarantined && !base.snapshot().at(0).quarantined;
    });
}

BENCHMARK(PreviewQuarantineBatch)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::cleaner
