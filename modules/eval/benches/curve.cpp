#include "check.hpp"
#include <didpix/eval/curve.hpp>

namespace didpix::eval {
namespace {
void RecallGrid(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Prediction> p;
    std::vector<Truth> refs;
    for (unsigned i = 0; i < n; ++i) {
        p.push_back({{i, 1}, i % 8, .9});
        refs.push_back({{i, 2}, i % 8});
    }
    auto score = [](size_t i, size_t j) { return i == j ? 1. : 0.; };
    auto m = match(p, refs, score);
    bench::measure(state, n, [&] {
        auto r = summarize(m, Interpolation::recall_101);
        return r.map.value == 1 && r.classes.size() == 8;
    });
}

BENCHMARK(RecallGrid)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
