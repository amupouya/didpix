#include "data.hpp"

namespace {
void PartitionVariableDensity(::benchmark::State &state) {
    auto w = inputs(100003);
    for (size_t i = 0; i < w.samples.size(); ++i) {
        w.samples[i].units.points = 1 + i % 8192;
    }
    didpix::bench::measure(state, 100003, [&] {
        auto l = bm::partition(w, 32);
        return l.batches.size() == 3126 && l.batches.back().count == 3 && l.total.items == 100003;
    });
}

BENCHMARK(PartitionVariableDensity);
} // namespace
