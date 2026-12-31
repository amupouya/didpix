#include "data.hpp"

namespace {
void BootstrapPairedBlocks(::benchmark::State &state) {
    auto x = evidence(4096);
    bm::Requirements r{};
    r.control = 2;
    didpix::bench::measure(
        state, 4096, [&] { return bm::compare(x, 0, x, 1, r).verdict == bm::Verdict::regressed; });
}

BENCHMARK(BootstrapPairedBlocks);
} // namespace
