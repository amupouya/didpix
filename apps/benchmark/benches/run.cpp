#include "data.hpp"

namespace {
void SchedulePreparedBatches(::benchmark::State &state) {
    auto s = bm::test::spec();
    s.batch = 32;
    auto p = bm::plan(inputs(65537), {&s, 1}, {.warmups = 1, .blocks = 1});
    didpix::bench::measure(state, 65537, [&] {
        size_t rows = 0;
        auto x = bm::run(p, [&](size_t, size_t) {
            return bm::Worker{[&](bm::Call c) {
                if (c.phase == bm::Phase::steady) {
                    rows += c.rows.size();
                }
            }};
        });
        return rows == 65537 && x.runs[0].blocks.size() == 1;
    });
}

BENCHMARK(SchedulePreparedBatches);
} // namespace
