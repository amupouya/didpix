#include <didpix/img/morph.hpp>
#include "cv.hpp"

namespace didpix::img {

// Select the structuring element independently of the operation so repeated passes use the same
// neighborhood.
void morph(View a, Writable b, Morph op, int w, int h, Element element, int iterations) {
    check(a, b);
    detail::kernel(w);
    detail::kernel(h);
    if (iterations < 1 || iterations > 64) {
        throw std::invalid_argument("Invalid morphology iteration count");
    }
    int shape, method;
    switch (element) {
    case Element::rect:
        shape = cv::MORPH_RECT;
        break;
    case Element::cross:
        shape = cv::MORPH_CROSS;
        break;
    case Element::ellipse:
        shape = cv::MORPH_ELLIPSE;
        break;
    default:
        throw std::invalid_argument("Unknown structuring element");
    }
    switch (op) {
    case Morph::erode:
        method = cv::MORPH_ERODE;
        break;
    case Morph::dilate:
        method = cv::MORPH_DILATE;
        break;
    case Morph::open:
        method = cv::MORPH_OPEN;
        break;
    case Morph::close:
        method = cv::MORPH_CLOSE;
        break;
    case Morph::gradient:
        method = cv::MORPH_GRADIENT;
        break;
    case Morph::top_hat:
        method = cv::MORPH_TOPHAT;
        break;
    case Morph::black_hat:
        method = cv::MORPH_BLACKHAT;
        break;
    default:
        throw std::invalid_argument("Unknown morphology operation");
    }
    cv::morphologyEx(detail::mat(a), detail::mat(b), method,
                     cv::getStructuringElement(shape, {w, h}), {-1, -1}, iterations);
}

} // namespace didpix::img
