#include <didpix/img/blend.hpp>
#include "cv.hpp"
#include <didpix/buf/access.hpp>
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

template <class Mask>
void render(View a, Writable out, const Mask &area, mask::Shape shape, Paint ink,
            const std::stop_token &stop) {
    check(a, out);
    opaque(a);
    if (shape != mask::Shape{static_cast<unsigned>(a.cols()), static_cast<unsigned>(a.rows())}) {
        throw std::invalid_argument("Mask extent mismatch");
    }
    const std::size_t n = channels(a.format());
    // Consume ordered runs, copying only uncovered gaps. Every output byte
    // is written once, including on checkerboard masks.
    int y = 0;
    std::size_t pos = 0;
    auto gap = [&](std::size_t end) {
        if (end > pos) {
            std::memcpy(out.row(y).data() + pos, a.row(y).data() + pos, end - pos);
        }
    };
    auto advance = [&](int next) {
        while (y < next) {
            mask::checkpoint(stop);
            gap(a.cols() * n);
            ++y;
            pos = 0;
        }
    };
    mask::scan(
        area, mask::full(shape),
        [&](mask::Run r) {
            advance(static_cast<int>(r.y));
            gap(r.x0 * n);
            const auto src = a.row(y);
            auto dst = out.row(y);
            for (std::size_t x = r.x0 * n; x < r.x1 * n; x += n) {
                for (std::size_t c = 0; c < n; ++c) {
                    dst[x + c] = mix(src[x + c], ink.color[c], ink.opacity);
                }
            }
            pos = r.x1 * n;
        },
        stop);
    advance(a.rows());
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
    render(a, out, area, area.shape(), ink, stop);
}

void paint(View a, Writable out, const mask::Dense &area, Paint ink, const std::stop_token &stop) {
    buf::disjoint(area.footprint(), out.bytes());
    render(a, out, area, mask::shape(area), ink, stop);
}

} // namespace didpix::img
