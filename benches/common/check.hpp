#pragma once

#include <benchmark/benchmark.h>
#include <cstdint>
#include <vector>

namespace didpix::bench {

/// Exercise the same operation before timing and retain an observable result.
/// A failed invariant invalidates the run instead of producing a fast time.
template <class Work>
void measure(benchmark::State &state, std::int64_t items, Work work) {
    if (!work()) {
        state.SkipWithError("Wrong result during warmup");
        return;
    }
    for (auto _ : state) {
        if (!work()) {
            state.SkipWithError("Wrong result during measurement");
            return;
        }
    }
    state.SetLabel(DIDPIX_BENCH_SOURCE);
    state.SetItemsProcessed(state.iterations() * items);
}
} // namespace didpix::bench
