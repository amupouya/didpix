#include "driver.hpp"
#include <opencv2/core.hpp>

namespace comparison {
void direct_flip(const Path &input, const Path &output) {
    cv::setNumThreads(1);
    constexpr size_t side = 416, frame = side * side * 3;
    auto data = load<std::byte>(input);
    if (data.size() % frame) {
        throw std::invalid_argument("Partial frame");
    }
    std::vector<std::byte> result(data.size());
    std::vector<cv::Mat> src, dst;
    for (size_t i = 0; i < data.size(); i += frame) {
        src.emplace_back(side, side, CV_8UC3, data.data() + i);
        dst.emplace_back(side, side, CV_8UC3, result.data() + i);
    }
    serve(output, [&] {
        for (size_t i = 0; i < src.size(); ++i) {
            cv::flip(src[i], dst[i], 1);
        }
        return std::span(result);
    });
}
} // namespace comparison
