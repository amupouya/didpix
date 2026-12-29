#include <didpix/img/tone.hpp>
#include "cv.hpp"
#include <algorithm>

namespace didpix::img {

Curve curve(double gain, double bias, double gamma) {
    if (!std::isfinite(gain) || !std::isfinite(bias) || !std::isfinite(gamma) || gamma <= 0) {
        throw std::invalid_argument("Invalid tone parameters");
    }
    Curve result;
    for (std::size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<std::uint8_t>(
            std::lround(255 * std::pow(std::clamp(gain * (i / 255.) + bias, 0., 1.), gamma)));
    }
    return result;
}

void tone(View a, Writable b, std::span<const Curve> curves) {
    check(a, b);
    const int n = channels(a.format());
    if (a.dtype() != DType::u8 || a.format() == Format::hsv || a.format() == Format::lab ||
        a.format() == Format::ycrcb ||
        (curves.size() != 1 && curves.size() != std::size_t(std::min(n, 3)))) {
        throw std::invalid_argument("Invalid u8 tone input or channel count");
    }
    std::array<std::uint8_t, 1024> lut;
    for (int x = 0; x < 256; ++x) {
        for (int c = 0; c < n; ++c) {
            lut[x * n + c] = c == 3 ? x : curves[curves.size() == 1 ? 0 : c][x];
        }
    }

    // The table is indexed by intensity first and channel second. An identity alpha column
    // preserves transparency.
    cv::LUT(detail::mat(a), cv::Mat(1, 256, CV_8UC(n), lut.data()), detail::mat(b));
}

void saturation(View a, Writable b, double factor) {
    check(a, b);
    if ((a.format() != Format::rgb && a.format() != Format::bgr) || a.dtype() != DType::u8 ||
        !std::isfinite(factor) || factor < 0 || factor > 16) {
        throw std::invalid_argument("Expected RGB8 or BGR8 and saturation in [0,16]");
    }
    const bool rgb = a.format() == Format::rgb;
    const double weights[]{rgb ? .299 : .114, .587, rgb ? .114 : .299};
    cv::Matx33d m;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            m(i, j) = (1 - factor) * weights[j] + (i == j ? factor : 0);
        }
    }
    cv::transform(detail::mat(a), detail::mat(b), m);
}

} // namespace didpix::img
