#include <didpix/img/blend.hpp>
#include "cv.hpp"
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <cstring>

namespace didpix::img {

void blend(View a, View b, Writable out, double weight) {
    check(a, out);
    check(b, out);
    if (!std::isfinite(weight) || weight < 0 || weight > 1) {
        throw std::invalid_argument("Invalid blend weight");
    }
    cv::addWeighted(detail::mat(a), 1 - weight, detail::mat(b), weight, 0, detail::mat(out));
}

void difference(View a, View b, Writable out) {
    check(a, out);
    check(b, out);
    cv::absdiff(detail::mat(a), detail::mat(b), detail::mat(out));
}

namespace {

std::byte mix(std::byte a, unsigned b, unsigned alpha) {
    return std::byte((std::to_integer<unsigned>(a) * (255 - alpha) + b * alpha + 127) / 255);
}

void opaque(View a) {
    if (a.dtype() != DType::u8 ||
        (a.format() != Format::rgb && a.format() != Format::bgr && a.format() != Format::gray)) {
        throw std::invalid_argument("Expected opaque gray, RGB or BGR u8");
    }
}

void check_paint(View a, Writable out, mask::Shape shape) {
    check(a, out);
    opaque(a);
    if (shape != mask::Shape{static_cast<unsigned>(a.cols()), static_cast<unsigned>(a.rows())}) {
        throw std::invalid_argument("Mask extent mismatch");
    }
}

// Read the mask once. OR detects any nonbinary byte without a second
// validation pass. Valid 0/1 bytes select either the source or the paint.
template <size_t N, bool replace>
void dense_row(const std::byte *src, std::byte *dst, const std::uint8_t *bits,
               std::ptrdiff_t stride, size_t count, Paint ink) {
    std::uint8_t seen = 0;
    for (size_t x = 0; x < count; ++x) {
        const auto bit = bits[static_cast<std::ptrdiff_t>(x) * stride];
        seen |= bit;
        const auto select = std::byte(0u - bit);
        for (size_t c = 0; c < N; ++c) {
            const auto pixel = src[x * N + c];
            const auto color =
                replace ? std::byte(ink.color[c]) : mix(pixel, ink.color[c], ink.opacity);
            dst[x * N + c] = (pixel & ~select) | (color & select);
        }
    }
    if (seen > 1) {
        throw std::invalid_argument("Nonbinary mask byte");
    }
}

template <size_t N, bool replace>
void render_dense(View a, Writable out, const mask::Dense &area, Paint ink,
                  const std::stop_token &stop) {
    const auto stride = area.strides()[2];
    const size_t width = a.cols();
    for (int y = 0; y < a.rows(); ++y) {
        const auto src = a.row(y);
        auto dst = out.row(y);
        for (size_t x = 0; x < width; x += 65536) {
            mask::checkpoint(stop);
            const auto *bits = &area.at({0, size_t(y), x});
            const auto n = std::min<size_t>(width - x, 65536);
            const auto *from = src.data() + N * x;
            auto *to = dst.data() + N * x;
            if (stride == 1) {
                dense_row<N, replace>(from, to, bits, 1, n, ink);
            } else {
                dense_row<N, replace>(from, to, bits, stride, n, ink);
            }
        }
    }
}

void copy_gap(const std::byte *src, std::byte *dst, size_t count) {
    if (count == 1) {
        *dst = *src;
    } else if (count) {
        std::memcpy(dst, src, count);
    }
}

// Runs are already ordered and validated. Walk each row once, including
// empty rows. No clipping, interval lookup or dense expansion is needed.
template <size_t N>
void render_runs(View a, Writable out, const mask::Runs &area, Paint ink,
                 const std::stop_token &stop) {
    const auto spans = area.spans();
    size_t i = 0;
    for (int y = 0; y < a.rows(); ++y) {
        mask::checkpoint(stop);
        const auto src = a.row(y);
        auto dst = out.row(y);
        size_t pos = 0;
        while (i < spans.size() && spans[i].y == static_cast<unsigned>(y)) {
            if ((i & 4095u) == 0) {
                mask::checkpoint(stop);
            }
            const auto run = spans[i++];
            const size_t begin = run.x0 * N, end = run.x1 * N;
            copy_gap(src.data() + pos, dst.data() + pos, begin - pos);
            if (N == 1 && ink.opacity == 255) {
                if (end == begin + 1) {
                    dst[begin] = std::byte(ink.color[0]);
                } else {
                    std::memset(dst.data() + begin, ink.color[0], end - begin);
                }
            } else {
                for (size_t x = begin; x < end; x += N) {
                    for (size_t c = 0; c < N; ++c) {
                        dst[x + c] = mix(src[x + c], ink.color[c], ink.opacity);
                    }
                }
            }
            pos = end;
        }
        copy_gap(src.data() + pos, dst.data() + pos, src.size() - pos);
    }
}

} // namespace

void over(View a, View fg, Writable out) {
    check(a, out);
    check(fg, out, Change::format);
    opaque(a);
    if (a.format() == Format::gray ||
        fg.format() != (a.format() == Format::rgb ? Format::rgba : Format::bgra)) {
        throw std::invalid_argument("Mismatched alpha source");
    }
    for (int y = 0; y < a.rows(); ++y) {
        auto bg = a.row(y), top = fg.row(y);
        auto dst = out.row(y);
        for (int x = 0; x < a.cols(); ++x) {
            for (int c = 0; c < 3; ++c) {
                dst[3 * x + c] = mix(bg[3 * x + c], std::to_integer<unsigned>(top[4 * x + c]),
                                     std::to_integer<unsigned>(top[4 * x + 3]));
            }
        }
    }
}

void paint(View a, Writable out, const mask::Runs &area, Paint ink, const std::stop_token &stop) {
    buf::disjoint(area.spans(), out.bytes());
    check_paint(a, out, area.shape());
    if (a.format() == Format::gray) {
        render_runs<1>(a, out, area, ink, stop);
    } else {
        render_runs<3>(a, out, area, ink, stop);
    }
    mask::checkpoint(stop);
}

void paint(View a, Writable out, const mask::Dense &area, Paint ink, const std::stop_token &stop) {
    buf::disjoint(area.footprint(), out.bytes());
    check_paint(a, out, mask::shape(area));
    if (a.format() == Format::gray) {
        const auto draw = ink.opacity == 255 ? render_dense<1, true> : render_dense<1, false>;
        draw(a, out, area, ink, stop);
    } else {
        const auto draw = ink.opacity == 255 ? render_dense<3, true> : render_dense<3, false>;
        draw(a, out, area, ink, stop);
    }
    mask::checkpoint(stop);
}

} // namespace didpix::img
