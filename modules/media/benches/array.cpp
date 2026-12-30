#include "check.hpp"
#include <didpix/media/array.hpp>

namespace didpix::media {
namespace {
void ReadNpyBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto side = static_cast<unsigned>(state.range(1));
    const auto pixels = side * side;
    tensor::Tensor image(tensor::DType::u8, {side, side}, pixels);
    auto data = image.write().flat();
    data[0] = std::byte{11};
    data[pixels - 1] = std::byte{127};
    const auto file = encode_npy(image.read());
    bench::measure(state, std::int64_t(n) * pixels, [&] {
        for (unsigned i = 0; i < n; ++i) {
            const auto output = npy(io::Reader(file));
            const auto bytes = output.read().flat();
            if (bytes.size() != pixels || bytes[0] != std::byte{11} ||
                bytes.back() != std::byte{127}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ReadNpyBatch)->Args({65536, 32})->Args({64, 1024});
} // namespace
} // namespace didpix::media
