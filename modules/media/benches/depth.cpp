#include "check.hpp"
#include <didpix/media/depth.hpp>
#include <didpix/media/array.hpp>

namespace didpix::media {
namespace {
void LoadDepthPlane(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<uint16_t> mm(n * n, 1250);
    auto file =
        encode_npy({std::as_bytes(std::span(mm)), tensor::DType::u16, tensor::Layout({n, n})});
    bench::measure(state, n * n, [&] {
        auto f = read_depth_plane(io::Reader(file), {}, scene::Metric{.001});
        return f.view().raw.storage().size() == 2 * n * n;
    });
}

BENCHMARK(LoadDepthPlane)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::media
