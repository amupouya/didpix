#pragma once

#include <didpix/img/view.hpp>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace didpix::img::detail {

/// External-memory headers only. OpenCV has no const-data constructor.
/// Source headers must be passed solely to input parameters.
template <class Byte>
cv::Mat mat(BasicView<Byte> a) {
    // Several OpenCV reductions and flattened kernels store counts in int.
    if (a.rows() > std::numeric_limits<int>::max() / a.cols() / channels(a.format())) {
        throw std::length_error("Too many samples for a single image kernel");
    }
    auto depth = a.dtype() == DType::u8 ? CV_8U : a.dtype() == DType::u16 ? CV_16U : CV_32F;
    return {a.rows(), a.cols(), CV_MAKETYPE(depth, channels(a.format())),
            const_cast<std::byte *>(a.bytes().data()), a.step()};
}

inline void gray8(View a) {
    if (a.format() != Format::gray || a.dtype() != DType::u8) {
        throw std::invalid_argument("Expected gray u8 pixels");
    }
}

inline void kernel(int size, int max = 255) {
    if (size <= 0 || size > max || size % 2 == 0) {
        throw std::invalid_argument("Expected bounded odd kernel size");
    }
}

} // namespace didpix::img::detail
