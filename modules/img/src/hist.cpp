#include <didpix/img/hist.hpp>
#include "cv.hpp"

namespace didpix::img {

Histogram histogram(View a, int channel) {
    const auto n = channels(a.format());
    if (a.dtype() != DType::u8 || channel < 0 || channel >= n) {
        throw std::invalid_argument("Invalid histogram channel");
    }
    Histogram counts{};
    for (int y = 0; y < a.rows(); ++y) {
        auto row = a.row(y);
        for (std::size_t x = channel; x < row.size(); x += n) {
            ++counts[std::to_integer<unsigned>(row[x])];
        }
    }
    return counts;
}

double threshold(View a, Writable b, Threshold method, double cutoff, bool invert) {
    check(a, b);
    detail::gray8(a);
    if (!std::isfinite(cutoff) || cutoff < 0 || cutoff > 255) {
        throw std::invalid_argument("Invalid threshold");
    }

    // Threshold selection and output polarity are independent flags in the backend.
    int mode = invert ? cv::THRESH_BINARY_INV : cv::THRESH_BINARY;
    switch (method) {
    case Threshold::fixed:
        break;
    case Threshold::otsu:
        mode |= cv::THRESH_OTSU;
        break;
    case Threshold::triangle:
        mode |= cv::THRESH_TRIANGLE;
        break;
    default:
        throw std::invalid_argument("Invalid threshold method");
    }
    return cv::threshold(detail::mat(a), detail::mat(b), cutoff, 255, mode);
}

void adaptive(View a, Writable b, int window, double offset, bool gaussian, bool invert) {
    check(a, b);
    detail::gray8(a);
    detail::kernel(window);
    if (window < 3 || !std::isfinite(offset) || std::abs(offset) > 255) {
        throw std::invalid_argument("Invalid adaptive threshold");
    }
    cv::adaptiveThreshold(detail::mat(a), detail::mat(b), 255,
                          gaussian ? cv::ADAPTIVE_THRESH_GAUSSIAN_C : cv::ADAPTIVE_THRESH_MEAN_C,
                          invert ? cv::THRESH_BINARY_INV : cv::THRESH_BINARY, window, offset);
}

void equalize(View a, Writable b) {
    check(a, b);
    detail::gray8(a);
    cv::equalizeHist(detail::mat(a), detail::mat(b));
}

void clahe(View a, Writable b, double clip, int x, int y) {
    check(a, b);
    if (a.format() != Format::gray || a.dtype() == DType::f32 || !std::isfinite(clip) ||
        clip <= 0 || clip > 256 || x < 1 || y < 1 || x > a.cols() || y > a.rows()) {
        throw std::invalid_argument("Invalid CLAHE parameters");
    }
    const auto tiles = std::int64_t(x) * y;
    if (tiles > (a.dtype() == DType::u8 ? 262144 : 512)) {
        throw std::length_error("CLAHE lookup limit exceeded");
    }
    cv::createCLAHE(clip, {x, y})->apply(detail::mat(a), detail::mat(b));
}

} // namespace didpix::img
