#include "data.hpp"

namespace {
void TrackTransientPeaks(::benchmark::State &state) {

    didpix::bench::measure(state, 65536, [&] {
        auto m = bm::baseline(bm::Counter::live, "arena", 0, 10);
        for (size_t i = 1; i <= 65536; ++i) {
            bm::observe(m, i, i % 4096);
        }
        return m.growth() == 4085;
    });
}

BENCHMARK(TrackTransientPeaks);
} // namespace
