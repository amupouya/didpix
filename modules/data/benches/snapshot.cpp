#include "check.hpp"
#include <didpix/data/snapshot.hpp>

namespace didpix::data {
namespace {
void OrderSamples(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Sample> samples(n);
    for (unsigned i = 0; i < n; ++i) {
        samples[i].ref = {{1, n - i}, 1};
    }
    bench::measure(state, n, [&] {
        Snapshot result({{1, 1}}, samples);
        return result.lower_bound({1, n}) == n - 1;
    });
}

BENCHMARK(OrderSamples)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::data
