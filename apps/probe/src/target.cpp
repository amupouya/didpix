#include <didpix/apps/probe/target.hpp>

namespace didpix::apps::probe {

tensor::Tensor target(Pattern pattern, size_t w, size_t h, size_t limit, std::stop_token stop) {
    if (w < 8 || h < 8 || pattern < Pattern::mixed || pattern > Pattern::geometry) {
        throw std::invalid_argument("Invalid calibration target");
    }
    tensor::checkpoint(stop);
    tensor::Tensor out(tensor::DType::u8, {h, w, 3}, limit);
    img::Writable pixels(out.write(), img::Format::rgb);
    if (pattern == Pattern::mixed) {
        img::calibration(pixels);
        tensor::checkpoint(stop);
        return out;
    }
    for (size_t y = 0; y < h; ++y) {
        tensor::checkpoint(stop);
        auto row = pixels.row(y);
        for (size_t x = 0; x < w; ++x) {
            // Different periods and asymmetric landmarks survive flips and centered crops.
            auto tone = 255ull * x / (w - 1);
            if (pattern == Pattern::geometry) {
                tone =
                    (x == w / 4 || y == h / 3) ? 255 : ((x * 13ull / w + y * 7ull / h) % 2) * 128;
            }
            for (size_t c = 0; c < 3; ++c) {
                auto value = pattern == Pattern::color
                                 ? ((x * 8ull / w >> c) & 1) * (255ull - 127ull * y / (h - 1))
                                 : tone;
                row[3 * x + c] = std::byte(value);
            }
        }
    }
    return out;
}

} // namespace didpix::apps::probe
