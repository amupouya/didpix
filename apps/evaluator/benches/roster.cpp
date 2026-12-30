#include "check.hpp"
#include <didpix/apps/evaluator/roster.hpp>

namespace didpix::apps::evaluator {
namespace {
void IndexSamples(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Source> rows;
    for (unsigned i = n; i > 0; --i) {
        rows.push_back({{{1, i}, 1}, 1, 1});
    }
    bench::measure(state, n, [&] {
        Roster r({1, 1}, eval::Split::test, rows);
        return r.id(rows.back().ref) == 0 && r.source(n - 1) == rows.front();
    });
}

BENCHMARK(IndexSamples)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::evaluator
