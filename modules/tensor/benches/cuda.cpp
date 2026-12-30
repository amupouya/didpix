#include "check.hpp"
#include <didpix/tensor/cuda.hpp>
#include <numeric>

namespace didpix::tensor {
namespace {

enum class Route { upload, download, device_copy };

// All three public operations complete synchronously. Time wall clock on
// preallocated storage and validate the entire payload outside the timer.
template <Route route>
void CudaTransfer(benchmark::State &state) {
    if (cuda_devices().empty()) {
        state.SkipWithError("CUDA device unavailable");
        return;
    }
    const auto n = static_cast<std::size_t>(state.range(0));
    const auto chunk = static_cast<std::size_t>(state.range(1));
    std::vector<std::uint32_t> input(n), output(n);
    std::iota(input.begin(), input.end(), 1u);
    const View source(std::as_bytes(std::span(input)), DType::u32, Layout({n}));
    const Writable target(std::as_writable_bytes(std::span(output)), DType::u32, Layout({n}));
    CudaPool pool(0, n * 8);
    const auto a = pool.allocate(DType::u32, {n});
    const auto b = pool.allocate(DType::u32, {n});
    if constexpr (route != Route::upload) {
        (void)a.upload(source);
    }
    const auto calls = 1 + (n - 1) / (chunk / 4);
    bench::measure(state, n, [&] {
        Transfer result{};
        if constexpr (route == Route::upload) {
            result = a.upload(source, chunk);
        } else if constexpr (route == Route::download) {
            result = a.download(target, chunk);
        } else {
            result = a.copy_to(b, chunk);
        }
        return result.calls == calls && result.bytes == n * 4;
    });
    if constexpr (route == Route::upload) {
        (void)a.download(target);
    } else if constexpr (route == Route::device_copy) {
        (void)b.download(target);
    }
    if (input != output) {
        state.SkipWithError("Incorrect CUDA transfer");
    }
}

void CudaRowWindow(benchmark::State &state) {
    if (cuda_devices().empty()) {
        state.SkipWithError("CUDA device unavailable");
        return;
    }
    CudaPool pool(0, 1048576);
    const auto source = pool.allocate(DType::f32, {512, 512});
    bench::measure(state, 1, [&] {
        const auto rows = source.rows(64, 128);
        return rows.bytes() == 262144 && rows.address() != source.address() &&
               pool.used() == 1048576;
    });
}

void TransferSizes(benchmark::internal::Benchmark *b) {
    b->Args({1024, 65536})->Args({1048576, 65536})->Args({1048576, 4194304})->UseRealTime();
}

BENCHMARK_TEMPLATE(CudaTransfer, Route::upload)->Apply(TransferSizes);
BENCHMARK_TEMPLATE(CudaTransfer, Route::download)->Apply(TransferSizes);
BENCHMARK_TEMPLATE(CudaTransfer, Route::device_copy)->Apply(TransferSizes);
BENCHMARK(CudaRowWindow)->UseRealTime();
} // namespace
} // namespace didpix::tensor
