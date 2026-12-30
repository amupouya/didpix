#include "check.hpp"
#include <didpix/eval/overlap.hpp>

namespace didpix::eval {
namespace {
void BoxSimilarity(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<geo::XYXY> boxes(n, {0, 0, 1, 1});
    geo::XYXY ref{0, 0, 2, 2};
    bench::measure(state, n, [&] {
        double sum = 0;
        for (auto b : boxes) {
            sum += similarity(b, ref);
        }
        return sum == .25 * n;
    });
}

BENCHMARK(BoxSimilarity)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
