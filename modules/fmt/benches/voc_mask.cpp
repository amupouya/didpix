#include "check.hpp"
#include <didpix/fmt/voc.hpp>

namespace didpix::fmt::voc {
namespace {
void DecodePaletteIds(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto colors = palette();
    std::vector<RGB> values(n, {128, 0, 0});
    bench::measure(state, n, [&] {
        auto ids = indices(values, colors);
        return ids.size() == n && ids.back() == 1;
    });
}

BENCHMARK(DecodePaletteIds)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::fmt::voc
