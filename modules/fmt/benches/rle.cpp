#include "check.hpp"
#include <didpix/fmt/rle.hpp>

namespace didpix::fmt::rle {
namespace {
void DecodeAlternatingRuns(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    mask::Shape shape{n, 1};
    Counts counts(n, 1);
    bench::measure(state, n, [&] {
        auto runs = coco(shape, counts);
        return runs.spans().size() == n / 2;
    });
}

BENCHMARK(DecodeAlternatingRuns)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::rle
