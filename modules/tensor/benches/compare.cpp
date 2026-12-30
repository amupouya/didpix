#include "check.hpp"
#include <didpix/tensor/compare.hpp>
#include <cmath>
#include <limits>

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

void StridedTolerance(benchmark::State &state) {
    const auto n = static_cast<std::size_t>(state.range(0));
    std::vector<float> actual(n * 2, -1);
    std::vector<std::int16_t> reference(n, 8);
    for (std::size_t i = 0; i < n; ++i) {
        actual[2 * i] = 8.25f;
    }
    const View a(std::as_bytes(std::span(actual)), DType::f32, Layout({n}, {2}, 0));
    const View b(std::as_bytes(std::span(reference)), DType::i16, Layout({n}));
    bench::measure(state, n, [&] {
        const auto d = compare(a, b, {0, 1.0 / 32});
        return d.finite_pairs == n && d.mismatches == 0 && d.mean_abs == .25;
    });
}

void FiniteMoments(benchmark::State &state) {
    const auto n = static_cast<std::size_t>(state.range(0));
    std::vector<float> data(n);
    for (std::size_t i = 0; i < n; i += 4) {
        data[i] = -1;
        data[i + 1] = 3;
        data[i + 2] = std::numeric_limits<float>::quiet_NaN();
        data[i + 3] = std::numeric_limits<float>::infinity();
    }
    const View input(std::as_bytes(std::span(data)), DType::f32, Layout({n}));
    bench::measure(state, n, [&] {
        const auto s = stats(input);
        return s.finite == n / 2 && s.nan == n / 4 && s.positive_inf == n / 4 && s.mean &&
               s.stddev && std::abs(*s.mean - 1) < 1e-12 && std::abs(*s.stddev - 2) < 1e-12;
    });
}

BENCHMARK(StridedTolerance)->Arg(1024)->Arg(65536);
BENCHMARK(FiniteMoments)->Arg(1024)->Arg(65536);
BENCHMARK(LastMismatch)->Arg(1024)->Arg(65536);
} // namespace
} // namespace didpix::tensor
