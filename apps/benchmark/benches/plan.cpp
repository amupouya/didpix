#include "data.hpp"

namespace {
void PairedSchedule(::benchmark::State &state) {
    auto w = inputs(32769);
    std::vector<bm::Spec> cases(4, bm::test::spec());
    for (auto &s : cases) {
        s.batch = 32;
    }
    didpix::bench::measure(state, 32769, [&] {
        auto p = bm::plan(w, cases);
        return p.order.size() == 40 && p.order[4].index == 3;
    });
}

BENCHMARK(PairedSchedule);
} // namespace
