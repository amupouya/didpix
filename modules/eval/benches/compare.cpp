#include "check.hpp"
#include <didpix/eval/compare.hpp>

namespace didpix::eval {
namespace {
void CompareLabelVersions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples;
    for (unsigned i = 0; i < n; ++i) {
        samples.push_back({i, i % 2, 7});
    }
    Versions a{1, 2, 3, 4, "box-iou", "camera", "px", "visible"}, b = a;
    b.labels++;
    std::vector<Truth> refs;
    for (unsigned i = 0; i < n; ++i) {
        refs.push_back({{i, 1}, 1});
    }
    auto score = [](auto, auto) { return 1.; };
    auto old = match({}, refs, score), now = match({}, {}, score);
    bench::measure(state, n, [&] {
        auto r = compare({a, samples, old}, {b, samples, now});
        return r.change == Change::labels && r.evidence.size() == n;
    });
}

BENCHMARK(CompareLabelVersions)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
