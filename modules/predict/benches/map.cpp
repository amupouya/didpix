#include "check.hpp"
#include <didpix/predict/map.hpp>
#include <array>

namespace didpix::predict {
namespace {
void RestoreCrops(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    pipe::Path path({9, 2}, {4096, 4096},
                    {{1, pipe::crop_map({4096, 4096}, {640, 640}, 512, 1024)}});
    std::vector<Detection> rows;
    rows.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        double x = i % 2 == 0 ? 0 : 640;
        rows.push_back({i, geo::XYXY{x, 5, x + 20, 10}, {1, .75, 0}});
    }
    bench::measure(state, n, [&] {
        const auto result = restore(path, 3, rows);
        return result.size() == n / 2 && result.back().row == n - 2 && result.front().tile == 3 &&
               result.back().bounds == geo::XYXY{512, 1029, 532, 1034};
    });
}

BENCHMARK(RestoreCrops)->Arg(16384)->Arg(131072);
} // namespace
} // namespace didpix::predict
