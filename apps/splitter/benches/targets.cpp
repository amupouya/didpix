#include "check.hpp"
#include <didpix/apps/splitter/targets.hpp>

namespace didpix::apps::splitter {
namespace {
void Apportion(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Weight> w;
    for (unsigned i = 0; i < n; ++i) {
        w.push_back({i, 1});
    }
    bench::measure(state, n, [&] {
        auto result = targets(10 * n + 1, w);
        return result.size() == n && result.front().count == 11 && result.back().count == 10;
    });
}

BENCHMARK(Apportion)->Arg(3)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::apps::splitter
