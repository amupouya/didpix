#include "check.hpp"
#include <didpix/apps/converter/plan.hpp>
#include "dataset.hpp"

namespace didpix::apps::converter {
namespace {
void AuditLosslessRoute(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(1, n);
    Source src(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping map({3, 1}, {11, 91});
    auto request = workload::request(1);
    auto preview = detect(src, map, request);
    bench::measure(state, n, [&] {
        Plan plan(preview);
        return plan.ready() && plan.report().totals.decisions == 0;
    });
}

BENCHMARK(AuditLosslessRoute)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::converter
