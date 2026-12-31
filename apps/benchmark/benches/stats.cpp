#include "data.hpp"

namespace {
void NearestRankAndDeviation(::benchmark::State &state) {
    std::vector<bm::Tick> v(1000000);
    for (size_t i = 0; i < v.size(); ++i) {
        v[i] = (i * 7919) % 1000000;
    }
    didpix::bench::measure(state, 1000000, [&] {
        auto d = bm::distribution(v);
        return d.p99 == 989999 && d.median == 499999;
    });
}

BENCHMARK(NearestRankAndDeviation);
} // namespace
