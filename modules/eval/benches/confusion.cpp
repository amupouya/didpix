#include "check.hpp"
#include <didpix/eval/confusion.hpp>

namespace didpix::eval {
namespace {
void CountCells(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Observation> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({0, i, 0, i % 2});
    }
    bench::measure(state, n, [&] {
        auto result = confusion(rows, 0);
        return result.observed == n && result.omitted == n / 2;
    });
}

BENCHMARK(CountCells)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::eval
