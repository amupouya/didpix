#include "check.hpp"
#include <didpix/eval/threshold.hpp>

namespace didpix::eval {
namespace {
void ChooseValidationCutoff(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Curve curve{n, {{}, Missing::no_classes}, {}};
    for (unsigned i = 1; i <= n; ++i) {
        curve.points.push_back({double(n - i + 1) / n, {i, 0, n - i}});
    }
    bench::measure(state, n, [&] {
        auto r = choose(curve, Split::validation, {1, 1});
        return r.cutoff == 1. / n;
    });
}

BENCHMARK(ChooseValidationCutoff)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
