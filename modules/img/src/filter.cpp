#include <didpix/img/filter.hpp>
#include "cv.hpp"
#include <didpix/buf/access.hpp>

namespace didpix::img {

void box(View a, Writable b, int size) {
    check(a, b);
    detail::kernel(size);
    cv::blur(detail::mat(a), detail::mat(b), {size, size});
}

void gaussian(View a, Writable b, int size, double sigma) {
    check(a, b);
    detail::kernel(size);
    if (!std::isfinite(sigma) || sigma < 0) {
        throw std::invalid_argument("Invalid Gaussian sigma");
    }
    cv::GaussianBlur(detail::mat(a), detail::mat(b), {size, size}, sigma);
}

void median(View a, Writable b, int size) {
    check(a, b);
    detail::kernel(size, a.dtype() == DType::u8 ? 255 : 5);
    cv::medianBlur(detail::mat(a), detail::mat(b), size);
}

// Unsharp masking uses the difference from a blurred copy, so the original pixels must remain
// available until the final blend.
void sharpen(View a, Writable b, int size, double amount, double sigma) {
    if (!std::isfinite(amount) || amount < 0 || amount > 64) {
        throw std::invalid_argument("Invalid sharpening amount");
    }
    gaussian(a, b, size, sigma);
    auto dst = detail::mat(b);
    cv::addWeighted(detail::mat(a), 1 + amount, dst, -amount, 0, dst);
}

void filter(View a, Writable b, int size, std::span<const float> weights, double bias) {
    check(a, b);
    detail::kernel(size);
    if (weights.size() != static_cast<std::size_t>(size * size) || !std::isfinite(bias)) {
        throw std::invalid_argument("Invalid filter dimensions or bias");
    }
    buf::disjoint(weights, b.bytes());
    for (float v : weights) {
        if (!std::isfinite(v)) {
            throw std::invalid_argument("Nonfinite weight");
        }
    }
    cv::Mat kernel(size, size, CV_32F, const_cast<float *>(weights.data()));
    cv::filter2D(detail::mat(a), detail::mat(b), -1, kernel, {-1, -1}, bias);
}

} // namespace didpix::img
