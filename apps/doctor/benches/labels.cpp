#include "check.hpp"
#include <didpix/apps/doctor/labels.hpp>

namespace didpix::apps::doctor {
namespace {
void AuditMissingLabels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<data::Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    data::Snapshot s({{1, 1}}, rows);
    ann::Schema schema(2, {{7, "fox"}});
    bench::measure(state, n, [&] {
        Report r({1, 1});
        labels(r, s, schema);
        return r.total() == n && r.findings()[0].rule == Rule::missing_label;
    });
}

BENCHMARK(AuditMissingLabels)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::doctor
