#include "check.hpp"
#include <didpix/tensor/size.hpp>
#include <array>

namespace didpix::tensor {
namespace {

void RowMajorLayout(benchmark::State &state) {
    Shape dims(state.range(0), 1);
    dims.front() = 8;
    dims.back() = 512;
    bench::measure(state, 1, [&] {
        const Layout layout(dims);
        return layout.strides().front() == 512 && layout.bytes(DType::f32) == 16384;
    });
}

void InferBatch(benchmark::State &state) {
    constexpr std::array<std::int64_t, 4> signature{-1, 3, 320, 512};
    const Shape expected{8, 3, 320, 512};
    bench::measure(state, 1, [&] { return infer(signature, 8 * 3 * 320 * 512) == expected; });
}

void SignedOffset(benchmark::State &state) {
    const Layout input({320, 512, 3}, {1600, -3, 1}, 511 * 3);
    const Shape index{17, 150, 2};
    bench::measure(state, 1, [&] { return input.offset(index) == 17 * 1600 + 361 * 3 + 2; });
}

// Same mixed image batch shapes with and without constructing stride storage.
template <bool SizesOnly>
void PlanPayloads(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Shape> shapes;
    shapes.reserve(n);
    for (unsigned i = 0; i < n; ++i) {
        shapes.push_back({1 + i % 8, 3, 320, 512});
    }
    const auto expected = std::uint64_t{n / 8} * 36 * 3 * 320 * 512 * 2;
    bench::measure(state, n, [&] {
        std::uint64_t total = 0;
        for (const auto &shape : shapes) {
            if constexpr (SizesOnly) {
                total += compact_size(shape).bytes(DType::f16);
            } else {
                total += Layout(shape).bytes(DType::f16);
            }
        }
        return total == expected;
    });
}

BENCHMARK_TEMPLATE(PlanPayloads, false)->Arg(65536)->Arg(524288);
BENCHMARK_TEMPLATE(PlanPayloads, true)->Arg(65536)->Arg(524288);
BENCHMARK(RowMajorLayout)->Arg(4)->Arg(64);
BENCHMARK(InferBatch);
BENCHMARK(SignedOffset);
} // namespace
} // namespace didpix::tensor
