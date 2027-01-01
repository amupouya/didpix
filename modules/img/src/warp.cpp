#include <didpix/img/warp.hpp>
#include "cv.hpp"
#include <cstring>

#if (defined(__x86_64__) || defined(__i386__)) && (defined(__GNUC__) || defined(__clang__))
#define DIDPIX_IMG_SSSE3
#include <tmmintrin.h>
#endif

namespace didpix::img {

namespace {

geo::Extent2 size(auto image) {
    return {static_cast<unsigned>(image.cols()), static_cast<unsigned>(image.rows())};
}

int method(Sample s, bool scaling) {
    switch (s) {
    case Sample::nearest:
        return scaling ? cv::INTER_NEAREST_EXACT : cv::INTER_NEAREST;
    case Sample::linear:
        return cv::INTER_LINEAR;
    case Sample::cubic:
        return cv::INTER_CUBIC;
    case Sample::lanczos:
        return cv::INTER_LANCZOS4;
    case Sample::area:
        if (scaling) {
            return cv::INTER_AREA;
        }
    }
    throw std::invalid_argument("Unsupported sampling method");
}

int boundary(Border b) {
    switch (b) {
    case Border::constant:
        return cv::BORDER_CONSTANT;
    case Border::replicate:
        return cv::BORDER_REPLICATE;
    case Border::reflect:
        return cv::BORDER_REFLECT_101;
    }
    throw std::invalid_argument("Unknown border mode");
}

cv::Scalar value(Fill v) {
    for (double x : v) {
        if (!std::isfinite(x)) {
            throw std::invalid_argument("Nonfinite fill");
        }
    }
    return {v[0], v[1], v[2], v[3]};
}

void sampling_range(View a, Writable b) {
    // OpenCV's exact nearest resize uses signed 16.16 increments. Projective
    // sampling uses signed short coordinates. Reject before touching output.
    if (a.cols() >= 32767 || a.rows() >= 32767 || b.cols() >= 32767 || b.rows() >= 32767) {
        throw std::length_error("Sampling exceeds coordinate range");
    }
}

#if defined(DIDPIX_IMG_SSSE3)
// Reverse five packed triples per shuffle. The extra input byte belongs
// to the next triple. Its output byte is replaced by the next iteration
// or the scalar tail. Both accesses stay within the logical row.
__attribute__((target("ssse3"))) void reflect_triples(const cv::Mat &src, cv::Mat &dst,
                                                      bool vertical) {
    const auto order = _mm_setr_epi8(13, 14, 15, 10, 11, 12, 7, 8, 9, 4, 5, 6, 1, 2, 3, 0);
    for (int y = 0; y < src.rows; ++y) {
        const auto *row = src.ptr(y);
        auto *out = dst.ptr(vertical ? src.rows - 1 - y : y);
        int bytes = src.cols * 3;
        // Backward reads can defeat hardware prefetch. Only look ahead
        // when the next row fits comfortably in a small data cache.
        if (bytes <= 16384 && y + 1 < src.rows) {
            const auto *next = src.ptr(y + 1);
            for (int x = 0; x < bytes; x += 64) {
                __builtin_prefetch(next + x);
            }
        }
        while (bytes >= 16) {
            __m128i v;
            std::memcpy(&v, row + bytes - 16, sizeof(v));
            v = _mm_shuffle_epi8(v, order);
            std::memcpy(out, &v, sizeof(v));
            out += 15;
            bytes -= 15;
        }
        while (bytes) {
            bytes -= 3;
            std::memcpy(out, row + bytes, 3);
            out += 3;
        }
    }
}
#endif

void scale_to(View a, Writable b, int interpolation) {
    auto dst = detail::mat(b);
    cv::resize(detail::mat(a), dst, dst.size(), 0, 0, interpolation);
}

} // namespace

geo::Map2 resize(View a, Writable b, Sample s) {
    check(a, b, Change::extent);
    if (s == Sample::nearest) {
        sampling_range(a, b);
    }
    auto m = geo::resize(size(a), size(b));
    scale_to(a, b, method(s, true));
    return m;
}

geo::Padding letterbox(View a, Writable b, Fill fill, Sample s) {
    check(a, b, Change::extent);
    if (s == Sample::nearest) {
        sampling_range(a, b);
    }
    auto p = geo::letterbox(size(a), size(b));
    const int interpolation = method(s, true);
    auto dst = detail::mat(b);
    auto color = value(fill);
    // Only touch padding and write the resized image directly to the inner ROI.
    int x = p.left, y = p.top, w = p.resized.width, h = p.resized.height;
    if (y) {
        dst.rowRange(0, y).setTo(color);
    }
    if (p.bottom) {
        dst.rowRange(y + h, b.rows()).setTo(color);
    }
    if (x) {
        dst.colRange(0, x).setTo(color);
    }
    if (p.right) {
        dst.colRange(x + w, b.cols()).setTo(color);
    }
    scale_to(a, b.roi(x, y, w, h), interpolation);
    return p;
}

geo::Map2 pad(View a, Writable b, int x, int y, Border border, Fill fill) {
    check(a, b, Change::extent);
    if (x < 0 || y < 0 || x > b.cols() - a.cols() || y > b.rows() - a.rows()) {
        throw std::invalid_argument("Padding does not fit");
    }
    cv::copyMakeBorder(detail::mat(a), detail::mat(b), y, b.rows() - a.rows() - y, x,
                       b.cols() - a.cols() - x, boundary(border), value(fill));
    return geo::translate({double(x), double(y)});
}

geo::Map2 flip(View a, Writable b, bool h, bool v) {
    check(a, b);
    auto src = detail::mat(a), dst = detail::mat(b);
#if defined(DIDPIX_IMG_SSSE3)
    if (h && src.type() == CV_8UC3 && __builtin_cpu_supports("ssse3")) {
        reflect_triples(src, dst, v);
        return geo::flip(size(a), h, v);
    }
#endif
    if (h || v) {
        cv::flip(src, dst, h ? (v ? -1 : 1) : 0);
    } else {
        src.copyTo(dst);
    }
    return geo::flip(size(a), h, v);
}

geo::Map2 orient(View a, Writable b, int o) {
    if (o < 1 || o > 8) {
        throw std::invalid_argument("Invalid EXIF orientation");
    }
    if (o <= 4) {
        return flip(a, b, o == 2 || o == 3, o == 3 || o == 4);
    }
    check(a, b, Change::extent);
    if (b.cols() != a.rows() || b.rows() != a.cols()) {
        throw std::invalid_argument("Expected transposed output");
    }
    auto src = detail::mat(a), dst = detail::mat(b);
    if (o == 6 || o == 8) {
        cv::rotate(src, dst, o == 6 ? cv::ROTATE_90_CLOCKWISE : cv::ROTATE_90_COUNTERCLOCKWISE);
    } else {
        cv::transpose(src, dst);
        if (o == 7) {
            cv::flip(dst, dst, -1);
        }
    }
    return geo::then(geo::Map2({0, 1, 0, 1, 0, 0, 0, 0, 1}),
                     geo::flip(size(b), o == 6 || o == 7, o == 7 || o == 8));
}

void warp(View a, Writable b, const geo::Map2 &map, Sample s, Border border, Fill fill) {
    check(a, b, Change::extent);
    sampling_range(a, b);
    // OpenCV addresses centers at integers. Invert once using geo's scaled arithmetic.
    auto inverse = geo::then(geo::then(geo::translate({.5, .5}), geo::inverse(map)),
                             geo::translate({-.5, -.5}));
    const auto side = geo::map_point(inverse, {0, 0}).side;
    for (double x : {0., b.cols() - 1.}) {
        for (double y : {0., b.rows() - 1.}) {
            auto p = geo::map_point(inverse, {x, y});
            if (!side || p.side != side) {
                throw std::invalid_argument("Projective horizon in output");
            }
            if (border == Border::reflect &&
                (std::abs(p.point.x) > 32760 || std::abs(p.point.y) > 32760)) {
                throw std::range_error("Reflected sample outside coordinate range");
            }
        }
    }
    auto dst = detail::mat(b);
    cv::warpPerspective(detail::mat(a), dst, cv::Matx33d(inverse.matrix().data()), dst.size(),
                        method(s, false) | cv::WARP_INVERSE_MAP, boundary(border), value(fill));
}

} // namespace didpix::img
