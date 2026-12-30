#include "check.hpp"
#include <didpix/apps/evaluator/confusion.hpp>

namespace didpix::apps::evaluator {
namespace {
void IndexPixels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Roster roster({}, eval::Split::test, {{{{2, 7}, 1}, 1, 1}});
    std::vector<eval::Observation> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({0, i, 0, i % 2});
    }
    bench::measure(state, n, [&] {
        Matrix matrix(roster, Element::pixel, rows, 0);
        return matrix.report().omitted == n / 2 &&
               matrix.page({0, 0}, n / 2 - 1, 1).at(0).element == n - 2;
    });
}

BENCHMARK(IndexPixels)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::apps::evaluator
