#include "check.hpp"
#include <didpix/media/seq.hpp>

namespace didpix::media {
namespace {
void DecodeSparseSequence(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Stamp> frames;
    std::vector<size_t> requested;
    for (unsigned i = 0; i < n; ++i) {
        frames.push_back({i});
        requested.push_back(n - i - 1);
    }
    Timeline t({}, frames);
    tensor::Tensor image(tensor::DType::u8, {128, 128}, 16384);
    auto file = encode_image({image.read(), img::Format::gray});
    auto open = [&](size_t i) -> std::optional<io::Reader> {
        if (i % 4 == 0) {
            return {};
        }
        return io::Reader(file);
    };
    bench::measure(state, n, [&] {
        size_t ready = 0;
        sequence(t, requested, open,
                 [&](SequenceFrame &&row) { ready += row.state == FrameState::ready; });
        return ready == 3 * n / 4;
    });
}

BENCHMARK(DecodeSparseSequence)->Arg(256)->Arg(2048);
} // namespace
} // namespace didpix::media
