#include "check.hpp"
#include <didpix/apps/doctor/report.hpp>

namespace didpix::apps::doctor {
namespace {
void CapViolationWitnesses(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::measure(state, n, [&] {
        Report r({2, 1}, {}, {.output = 64});
        r.begin(Check::shapes, n);
        for (unsigned i = 0; i < n; ++i) {
            r.add(Rule::outside, {data::Ref{{2, i}, 1}});
        }
        return r.count(Severity::error) == n && r.findings().size() == 64;
    });
}

BENCHMARK(CapViolationWitnesses)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::doctor
