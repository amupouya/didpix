#include "check.hpp"
#include <didpix/apps/augmentor/synthetic.hpp>

namespace didpix::apps::augmentor {
namespace {
void GenerateBoundaryMarkers(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * n * 3);
    img::Writable dest({bytes, img::DType::u8, tensor::Layout({n, n, 3})}, img::Format::rgb);
    bench::measure(state, n * n, [&] {
        auto r = pattern(dest);
        return r.origin == ann::Origin::synthetic && bytes[2] == std::byte{32} &&
               bytes.back() == std::byte{224};
    });
}

BENCHMARK(GenerateBoundaryMarkers)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::augmentor
