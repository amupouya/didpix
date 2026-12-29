#include <didpix/img/edge.hpp>
#include "cv.hpp"

namespace didpix::img {

// Derivatives can be negative even for unsigned input. Keep the signed response in floating
// point.
void derivative(View a, Writable b, Derivative op) {
    check(a, b, Change::type);
    if (a.format() != Format::gray || b.dtype() != DType::f32) {
        throw std::invalid_argument("Expected gray input and gray f32 output");
    }
    auto src = detail::mat(a), dst = detail::mat(b);
    switch (op) {
    case Derivative::laplacian:
        cv::Laplacian(src, dst, CV_32F);
        break;
    case Derivative::sobel_x:
    case Derivative::sobel_y:
        cv::Sobel(src, dst, CV_32F, op == Derivative::sobel_x, op == Derivative::sobel_y);
        break;
    case Derivative::scharr_x:
    case Derivative::scharr_y:
        cv::Scharr(src, dst, CV_32F, op == Derivative::scharr_x, op == Derivative::scharr_y);
        break;
    default:
        throw std::invalid_argument("Unknown derivative");
    }
}

void canny(View a, Writable b, double low, double high, int aperture, bool l2) {
    check(a, b);
    detail::gray8(a);
    if (!std::isfinite(low) || !std::isfinite(high) || low < 0 || low > high || high > 1000000 ||
        (aperture != 3 && aperture != 5 && aperture != 7)) {
        throw std::invalid_argument("Invalid Canny thresholds or aperture");
    }
    cv::Canny(detail::mat(a), detail::mat(b), low, high, aperture, l2);
}

} // namespace didpix::img
