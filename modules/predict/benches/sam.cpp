#include "check.hpp"
#include <didpix/predict/sam.hpp>

namespace didpix::predict {
namespace {
void SamClickHistory(benchmark::State &state) {
    const auto count = static_cast<size_t>(state.range(0));
    std::vector<Click> clicks;
    for (size_t i = 0; i < count; ++i) {
        clicks.push_back({{double(2 * i), double(i)}, i % 2 == 0});
    }
    // A non-square source maps to a 1024 x 512 canvas. Each source pixel
    // spans half a model pixel on either axis.
    constexpr size_t requests = 4096;
    bench::measure(state, requests * count, [&] {
        for (size_t i = 0; i < requests; ++i) {
            const auto mapped = sam_points({2048, 1024}, clicks);
            if (mapped.labels.size() != count || mapped.xy.size() != 2 * count ||
                mapped.xy[2 * count - 2] != float(count - 1) ||
                mapped.xy.back() != 0.5f * float(count - 1) ||
                mapped.labels.back() != static_cast<int64_t>(count % 2)) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SamClickHistory)->Arg(1)->Arg(256)->UseRealTime();
} // namespace
} // namespace didpix::predict
