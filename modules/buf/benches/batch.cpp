#include "check.hpp"
#include <didpix/buf/batch.hpp>

namespace didpix::buf {
namespace {
void PlanBatches(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Limits cap{1024, 1u << 20};
    bench::measure(state, n, [&] {
        size_t left = n, chunks = 0;
        while (left) {
            left -= batch_size(left, cap, 1024);
            ++chunks;
        }
        return chunks == (n + 1023) / 1024;
    });
}

BENCHMARK(PlanBatches)->Arg(1024)->Arg(1048576);
} // namespace
} // namespace didpix::buf
