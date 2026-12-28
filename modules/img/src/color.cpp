#include <didpix/img/color.hpp>
#include "cv.hpp"
#include <algorithm>

namespace didpix::img {

namespace {

using enum Format;

int direct(Format a, Format b) {
    if (a == rgb || a == bgr || a == rgba || a == bgra) {
        const bool red = a == rgb || a == rgba;
        switch (b) {
        case gray:
            return red ? cv::COLOR_RGB2GRAY : cv::COLOR_BGR2GRAY;
        case hsv:
            return red ? cv::COLOR_RGB2HSV : cv::COLOR_BGR2HSV;
        case lab:
            return red ? cv::COLOR_RGB2Lab : cv::COLOR_BGR2Lab;
        case ycrcb:
            return red ? cv::COLOR_RGB2YCrCb : cv::COLOR_BGR2YCrCb;
        default: {
            const bool swap = red != (b == rgb || b == rgba);
            if (channels(a) == channels(b)) {
                return channels(a) == 3 ? cv::COLOR_RGB2BGR : cv::COLOR_RGBA2BGRA;
            }
            if (channels(a) == 4) {
                return swap ? cv::COLOR_RGBA2BGR : cv::COLOR_RGBA2RGB;
            }
            return swap ? cv::COLOR_RGB2BGRA : cv::COLOR_RGB2RGBA;
        }
        }
    }
    if (b != rgb && b != bgr && b != rgba && b != bgra) {
        return -1;
    }
    const bool red = b == rgb || b == rgba;
    switch (a) {
    case gray:
        return cv::COLOR_GRAY2RGB;
    case hsv:
        return red ? cv::COLOR_HSV2RGB : cv::COLOR_HSV2BGR;
    case lab:
        return red ? cv::COLOR_Lab2RGB : cv::COLOR_Lab2BGR;
    case ycrcb:
        return red ? cv::COLOR_YCrCb2RGB : cv::COLOR_YCrCb2BGR;
    default:
        throw std::invalid_argument("Invalid color conversion");
    }
}

} // namespace

void color(View a, Writable b) {
    check(a, b, Change::format);
    auto src = detail::mat(a), dst = detail::mat(b);
    if (a.format() == b.format()) {
        src.copyTo(dst);
        return;
    }
    if (a.dtype() == DType::u16 &&
        (a.format() == hsv || a.format() == lab || b.format() == hsv || b.format() == lab)) {
        throw std::invalid_argument("HSV and Lab require u8 or f32");
    }
    const auto code = direct(a.format(), b.format());
    if (code >= 0) {
        cv::cvtColor(src, dst, code, dst.channels());
        return;
    }
    // Only pairs of derived spaces require an RGB working buffer.
    const int first = direct(a.format(), rgb), second = direct(rgb, b.format());
    cv::Mat scratch(std::min(src.rows, 256), std::min(src.cols, 512), CV_MAKETYPE(src.depth(), 3));
    for (int y = 0; y < src.rows;) {
        const int h = std::min(scratch.rows, src.rows - y);
        for (int x = 0; x < src.cols;) {
            const int w = std::min(scratch.cols, src.cols - x);
            const cv::Rect tile(x, y, w, h);
            auto mid = scratch(cv::Rect(0, 0, w, h));
            cv::cvtColor(src(tile), mid, first);
            cv::cvtColor(mid, dst(tile), second, dst.channels());
            x += w;
        }
        y += h;
    }
}

} // namespace didpix::img
