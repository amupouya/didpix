#include "check.hpp"
#include <didpix/apps/doctor/baseline.hpp>
#include <didpix/apps/doctor/shapes.hpp>

namespace didpix::apps::doctor {
namespace {
void CompareViolations(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Report a({1, 1}), b({1, 2});
    a.begin(Check::shapes, n);
    b.begin(Check::shapes, n);
    for (unsigned i = 0; i < n; ++i) {
        a.add(Rule::outside, {data::Ref{{1, i}, 1}});
        b.add(Rule::outside, {data::Ref{{1, i}, 2}});
    }
    bench::measure(state, n, [&] {
        auto r = compare(a, b);
        return r.rows.size() == n;
    });
}

BENCHMARK(CompareViolations)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::doctor
