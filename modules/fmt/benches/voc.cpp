#include "check.hpp"
#include <didpix/fmt/voc.hpp>

namespace didpix::fmt::voc {
namespace {
void ConvertInclusivePixels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (pixels({1, 1, 100, 80}) != geo::XYXY{0, 0, 100, 80}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ConvertInclusivePixels)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::voc
