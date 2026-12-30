#include "check.hpp"
#include <didpix/apps/converter/stage.hpp>
#include "dataset.hpp"

namespace didpix::apps::converter {
namespace {
void StageYoloLabels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(1, n);
    Source src(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping map({3, 1}, {11, 91});
    auto request = workload::request(1);
    Plan plan(detect(src, map, request));
    size_t rows = 0;
    Store store = [&](auto &meta, auto bytes) {
        rows = meta.rows.size();
        benchmark::DoNotOptimize(bytes.data());
    };
    bench::measure(state, n, [&] {
        auto size = stage(plan, request, store);
        return rows == n && size == 18 * n;
    });
}

BENCHMARK(StageYoloLabels)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::converter
