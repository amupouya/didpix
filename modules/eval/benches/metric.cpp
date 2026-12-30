#include "check.hpp"
#include <didpix/eval/metric.hpp>

namespace didpix::eval {
namespace {
void DetectionRates(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Counts> counts(n, {2, 1, 2});
    bench::measure(state, n, [&] {
        for (auto c : counts) {
            auto r = rates(c);
            if (r.recall.value != .5 || r.iou.value != .4) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(DetectionRates)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
