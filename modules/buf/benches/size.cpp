#include "check.hpp"
#include <didpix/buf/size.hpp>
#include <array>

namespace didpix::buf {
namespace {
void CheckedShapes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::array<size_t, 3>> shapes(n, {2, 16, 3});
    bench::measure(state, n, [&] {
        size_t total = 0;
        for (auto &shape : shapes) {
            total += elements(shape);
        }
        return total == 96 * n;
    });
}

BENCHMARK(CheckedShapes)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::buf
