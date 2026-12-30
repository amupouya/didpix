#include "check.hpp"
#include <didpix/apps/inspector/memory.hpp>

namespace didpix::apps::inspector {
namespace {
void PlanWorkers(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    model::Report r;
    r.inputs = 1024;
    r.outputs = 512;
    r.weights = 65536;
    bench::measure(state, n, [&] {
        std::uint64_t total = 0;
        for (unsigned i = 0; i < n; ++i) {
            total += memory(r, {1 + i % 16, true}).total.value();
        }
        return total == std::uint64_t{n} * 65536 + std::uint64_t{n / 16} * 136 * 1536;
    });
}

BENCHMARK(PlanWorkers)->Arg(4096)->Arg(262144);
} // namespace
} // namespace didpix::apps::inspector
