#include "check.hpp"
#include <didpix/tensor/compare.hpp>

namespace didpix::tensor {
namespace {
void LastMismatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<float> a(n), b(n);
    b.back() = 1;
    View x{std::as_bytes(std::span(a)), DType::f32, Layout({n})};
    View y{std::as_bytes(std::span(b)), DType::f32, Layout({n})};
    bench::measure(state, n, [&] {
        auto result = compare(x, y);
        return result.mismatches == 1 && result.first == n - 1;
    });
}

BENCHMARK(LastMismatch)->Arg(1024)->Arg(65536);
} // namespace
} // namespace didpix::tensor
