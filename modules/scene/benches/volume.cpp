#include "check.hpp"
#include <didpix/scene/volume.hpp>

namespace didpix::scene {
namespace {
void BorrowVolumeSections(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    geo::Grid3 grid({256, 256, 256}, {}, {1, 1, 1});
    std::vector<std::byte> bytes(256 * 256 * 256);
    Volume v({1, 2, 3}, {4}, grid,
             tensor::View(bytes, tensor::DType::u8, tensor::Layout({256, 256, 256})));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto z = v.section(geo::Axis::z, i % 256);
            if (!z.values || z.values->flat().data() != bytes.data() + (i % 256) * 65536) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(BorrowVolumeSections)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::scene
