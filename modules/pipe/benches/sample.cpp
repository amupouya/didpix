#include "check.hpp"
#include <didpix/pipe/sample.hpp>

namespace didpix::pipe {
namespace {
void DrawCrops(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Sampler random({});
    bench::measure(state, n, [&] {
        unsigned valid = 0;
        for (unsigned i = 0; i < n; ++i) {
            auto crop = random.crop(128, 128, 64, 64, 1);
            valid += crop.window && crop.window->x <= 64 && crop.window->y <= 64;
        }
        return valid == n;
    });
}

BENCHMARK(DrawCrops)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::pipe
