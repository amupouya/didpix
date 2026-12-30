#include "check.hpp"
#include "fixture.hpp"
#include <didpix/mask/edit.hpp>

namespace didpix::mask {
namespace {
void PreviewFullCanvas(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto ink = fixture::stripe({n, n}, 0, n);
    const Tiles input({n, n}, {64, 64});
    const auto side = n / 64;
    bench::measure(state, side * side, [&] {
        const auto patch = preview(input, ink, Ink::paint, {side * side, n * side});
        return patch.changes.size() == side * side &&
               patch.changes.back().data.spans().size() == 64;
    });
}

BENCHMARK(PreviewFullCanvas)->Arg(1024)->Arg(4096);
} // namespace
} // namespace didpix::mask
