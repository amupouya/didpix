#include "check.hpp"
#include <didpix/mask/components.hpp>

namespace didpix::mask {
namespace {
void LabelVolume(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Run> spans;
    for (unsigned z = 0; z < n; ++z) {
        for (unsigned y = 0; y < 128; ++y) {
            for (unsigned x = 0; x < 128; x += 4) {
                spans.push_back({z, y, x, x + 1});
            }
        }
    }
    const Runs input({128, 128, n}, std::move(spans));
    bench::measure(state, n * 4096, [&] {
        const Labels labels(input, Connectivity::six, {n * 4096, 32});
        return labels.groups().size() == 32 && labels.groups().back().count == 128 * n &&
               labels.at({124, 127, n - 1}) == 32;
    });
}

BENCHMARK(LabelVolume)->Arg(8)->Arg(64);
} // namespace
} // namespace didpix::mask
