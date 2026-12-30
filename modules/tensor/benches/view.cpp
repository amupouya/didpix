#include "check.hpp"
#include <didpix/tensor/view.hpp>

namespace didpix::tensor {
namespace {

void BorrowWritable(benchmark::State &state) {
    Shape dims(state.range(0), 1);
    dims.back() = 512;
    const Layout layout(dims);
    std::vector<std::byte> bytes(2048);
    bench::measure(state, 1, [&] {
        const Writable view(bytes, DType::f32, layout);
        return view.footprint().data() == bytes.data() && view.footprint().size() == 2048;
    });
}

void AllocateZeroed(benchmark::State &state) {
    const auto n = static_cast<std::size_t>(state.range(0));
    bench::measure(state, n, [&] {
        const Tensor owner(DType::u8, {n}, n);
        return owner.read().storage().back() == std::byte{};
    });
}

// No element math here. Measure paired address traversal with and without row padding.
void WalkHWC(benchmark::State &state) {
    const std::ptrdiff_t pitch = 512 * 3 + state.range(0);
    std::vector<std::byte> bytes(320 * pitch);
    const View a(bytes, DType::u8, Layout({320, 512, 3}, {pitch, 3, 1}));
    const View b(bytes, DType::u8, Layout({320, 512, 3}));
    bench::measure(state, 320 * 512 * 3, [&] {
        std::size_t visited = 0, end = 0;
        blocks(a, b, [&](Block block) {
            visited += block.count;
            end = block.a + block.count;
        });
        return visited == 320 * 512 * 3 && end == static_cast<std::size_t>(319 * pitch + 1536);
    });
}

BENCHMARK(BorrowWritable)->Arg(4)->Arg(8)->Arg(16)->Arg(64);
BENCHMARK(AllocateZeroed)->Arg(4096)->Arg(1048576);
BENCHMARK(WalkHWC)->Arg(0)->Arg(64);
} // namespace
} // namespace didpix::tensor
