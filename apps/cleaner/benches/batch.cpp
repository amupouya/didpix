#include "check.hpp"
#include <didpix/apps/cleaner/batch.hpp>
#include "png.hpp"

namespace didpix::apps::cleaner {
namespace {
void VerifyPng(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::Png png(n);
    Job jobs[]{{{1, 1}, png.reader(state.range(1)), {}}};
    Readback staged;
    Stage save = [&](const Corrected &item, auto bytes) {
        staged = {item.origin, {bytes.begin(), bytes.end()}, item.labels};
    };
    Reopen reopen = [&](auto) { return std::move(staged); };
    bench::measure(state, n * n, [&] { return run(jobs, save, reopen).passed(); });
}

BENCHMARK(VerifyPng)->ArgsProduct({{32, 512}, {0, 1}});
} // namespace
} // namespace didpix::apps::cleaner
