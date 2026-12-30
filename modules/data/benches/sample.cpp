#include "check.hpp"
#include <didpix/data/sample.hpp>

namespace didpix::data {
namespace {
void InspectOrderedSamples(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    bench::measure(state, n, [&] {
        auto r = inspect(rows);
        return r.examined == n && r.valid();
    });
}

BENCHMARK(InspectOrderedSamples)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::data
