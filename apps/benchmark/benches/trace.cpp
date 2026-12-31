#include "data.hpp"

namespace {
void RecordOverlap(::benchmark::State &state) {

    didpix::bench::measure(state, 11, [&] {
        bm::Trace t;
        for (int i = 0; i < 11; ++i) {
            t.record({static_cast<bm::Stage>(i), bm::Tick(i), 20});
        }
        t.check(20);
        return t.at(bm::Stage::render)->begin == 9;
    });
}

BENCHMARK(RecordOverlap);
} // namespace
