#include "check.hpp"
#include <didpix/data/diff.hpp>

namespace didpix::data {
namespace {
void CompareLocators(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> rows(n);
    for (unsigned i = 0; i < n; ++i) {
        rows[i].ref = {{1, i}, 1};
    }
    auto other = rows;
    for (unsigned i = 1; i < n; i += 2) {
        other[i].locator = "changed.jpg";
    }
    bench::measure(state, n, [&] {
        size_t hits = 0;
        for (unsigned i = 0; i < n; ++i) {
            hits += compare(&rows[i], &other[i]).differs(Aspect::locator);
        }
        return hits == n / 2;
    });
}

BENCHMARK(CompareLocators)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::data
