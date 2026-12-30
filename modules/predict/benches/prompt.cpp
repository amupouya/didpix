#include "check.hpp"
#include <didpix/predict/prompt.hpp>
#include <array>

namespace didpix::predict {
namespace {
void GuideClicks(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const pipe::Path path({9, 2}, {4096, 4096},
                          {{1, pipe::crop_map({4096, 4096}, {512, 512}, 32, 64)}});
    Prompt prompt;
    for (size_t i = 0; i < 256; ++i) {
        prompt.clicks.push_back({{double(i + 32), 65}, i % 2 == 0});
    }
    bench::measure(state, n * 256, [&] {
        for (size_t i = 0; i < n; ++i) {
            const auto guided = guide(prompt, path, {.clicks = true});
            if (guided.clicks.size() != 256 || guided.clicks.back().point != geo::Point2{255, 1} ||
                guided.clicks.back().positive || !guided.clicks.front().positive) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(GuideClicks)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::predict
