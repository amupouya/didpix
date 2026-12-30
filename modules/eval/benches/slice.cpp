#include "check.hpp"
#include <didpix/eval/slice.hpp>

namespace didpix::eval {
namespace {
void SliceByScene(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 0; i < n; ++i) {
        samples.push_back({i, i % 2, 7});
    }
    std::vector<Prediction> p;
    std::vector<Truth> refs;
    for (unsigned i = 0; i < n; ++i) {
        p.push_back({{i, 1}, i % 8, .9});
        refs.push_back({{i, 2}, i % 8});
    }
    auto score = [](size_t i, size_t j) { return i == j ? 1. : 0.; };
    auto m = match(p, refs, score);
    bench::measure(state, n, [&] {
        auto r = slice(m, samples, {.scene = 1});
        return r.samples.size() == n / 2 && r.counts.tp == n / 2;
    });
}

BENCHMARK(SliceByScene)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
