#include "check.hpp"
#include <didpix/media/volume.hpp>

namespace didpix::media {
namespace {
void InflateVoxelGrid(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    GridInfo info{{1, 2, 3},   {17, .001, geo::Hand::left}, {n, n, n}, {10, 20, 30}, {2, 4, 7},
                  {0, 0, 0, 1}};
    tensor::Tensor values(tensor::DType::u8, {n, n, n, 1}, n * n * n);
    values.write().flat().back() = std::byte{91};
    auto data = encode_volume(VolumeFile(info, std::move(values)));
    bench::measure(state, n * n * n, [&] {
        auto decoded = read_volume(io::Reader(data));
        auto section = decoded.view().section(geo::Axis::z, n - 1);
        return section.values && section.values->flat().back() == std::byte{91};
    });
}

BENCHMARK(InflateVoxelGrid)->Arg(64)->Arg(256);
} // namespace
} // namespace didpix::media
