#include <didpix/img/quality.hpp>
#include "cv.hpp"
#include <didpix/img/edge.hpp>
#include <didpix/img/hist.hpp>
#include <algorithm>
#include <limits>

namespace didpix::img {

Exposure exposure(View a, int dark, int bright) {
    detail::gray8(a);
    if (dark < 0 || bright > 255 || dark >= bright) {
        throw std::invalid_argument("Invalid exposure thresholds");
    }
    const auto counts = histogram(a);
    const double n = double(a.rows()) * a.cols();
    double sum = 0, lo = 0, hi = 0, var = 0;
    for (int i = 0; i < 256; ++i) {
        sum += i * double(counts[i]);
        if (i <= dark) {
            lo += counts[i];
        }
        if (i >= bright) {
            hi += counts[i];
        }
    }
    const double mean = sum / n;
    for (int i = 0; i < 256; ++i) {
        var += (i - mean) * (i - mean) * counts[i];
    }
    return {mean, std::sqrt(var / n), lo / n, hi / n};
}

double sharpness(View a, const std::stop_token &stop) {
    detail::gray8(a);
    tensor::checkpoint(stop);
    constexpr int width = 512, height = 256;
    const int rows = std::min(a.rows(), height + 2), cols = std::min(a.cols(), width + 2);
    tensor::Tensor scratch(DType::f32, {std::size_t(rows), std::size_t(cols)},
                           (height + 2) * (width + 2) * sizeof(float));
    Writable buffer(scratch.write(), Format::gray);
    double total = 0, mean = 0, m2 = 0;
    for (int y = 0; y < a.rows();) {
        int h = std::min(height, a.rows() - y), top = y > 0;
        for (int x = 0; x < a.cols();) {
            tensor::checkpoint(stop);
            int w = std::min(width, a.cols() - x), left = x > 0;
            auto tile = a.roi(x - left, y - top, w + left + (x + w < a.cols()),
                              h + top + (y + h < a.rows()));
            derivative(tile, buffer.roi(0, 0, tile.cols(), tile.rows()), Derivative::laplacian);
            cv::Scalar avg, sd;
            cv::meanStdDev(detail::mat(buffer.roi(left, top, w, h)), avg, sd);
            // Merge population moments, excluding halo samples and between-tile bias.
            const double n = w * h, delta = avg[0] - mean;
            m2 += sd[0] * sd[0] * n + delta * delta * total * n / (total + n);
            total += n;
            mean += delta * n / total;
            x += w;
        }
        y += h;
    }
    return m2 / total;
}

double psnr(View a, View b) {
    if (a.dtype() == DType::f32 || a.dtype() != b.dtype() || a.format() != b.format() ||
        a.rows() != b.rows() || a.cols() != b.cols()) {
        throw std::invalid_argument("Expected matching integer images");
    }
    const double peak = a.dtype() == DType::u8 ? 255 : 65535;
    const double sse = cv::norm(detail::mat(a), detail::mat(b), cv::NORM_L2SQR);
    if (sse == 0) {
        return std::numeric_limits<double>::infinity();
    }
    return 10 * std::log10(peak * peak * a.rows() * a.cols() * channels(a.format()) / sse);
}

} // namespace didpix::img
