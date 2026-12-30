#include "check.hpp"
#include <didpix/buf/view.hpp>

namespace didpix::buf {
namespace {
void ViewStrided(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<int> data(n * 8, 1);
    View<const int, 2> view(std::span<const int>{data}, {n, 4}, {8, 1});
    bench::measure(state, n, [&] {
        unsigned sum = 0;
        benchmark::DoNotOptimize(data.data());
        for (size_t i = 0; i < n; ++i) {
            sum += view.at({i, 3});
        }
        return sum == n;
    });
}

BENCHMARK(ViewStrided)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::buf
