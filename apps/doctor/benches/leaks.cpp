#include "check.hpp"
#include <didpix/apps/doctor/leaks.hpp>

namespace didpix::apps::doctor {
namespace {
void AuditUniqueCopies(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Copy> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{{1, i}, 1}, i % 2, {1, 2, i + 1}, {}});
    }
    bench::measure(state, n, [&] {
        Report r({1, 1});
        copies(r, rows);
        return r.total() == 0;
    });
}

BENCHMARK(AuditUniqueCopies)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::doctor
