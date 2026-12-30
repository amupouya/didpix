#include "check.hpp"
#include <didpix/media/video.hpp>

namespace didpix::media {
namespace {
void DecodeVideoStream(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    tensor::Tensor pixels(tensor::DType::u8, {96, 128, 3}, 96 * 128 * 3);
    pixels.write().flat()[0] = std::byte{211};
    img::View rgb(pixels.read(), img::Format::rgb);
    std::vector<VideoSample> frames;
    for (unsigned i = 0; i < n; ++i) {
        frames.push_back({rgb, i * 40});
    }
    auto data = encode_video(frames);
    bench::measure(state, n, [&] {
        Video video{io::Reader(data)};
        size_t count = 0;
        while (auto f = video.next()) {
            if (f->view().bytes()[0] != std::byte{211}) {
                return false;
            }
            ++count;
        }
        return count == n;
    });
}

BENCHMARK(DecodeVideoStream)->Arg(64)->Arg(512);
} // namespace
} // namespace didpix::media
