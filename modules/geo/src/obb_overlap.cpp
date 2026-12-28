#include "obb_ops.hpp"
#include <didpix/geo/pred.hpp>
#include <algorithm>
#include <limits>

namespace didpix::geo {

namespace {

// Keep corners relative to each center. A common large translation must
// not round unequal widths to the same pair of world coordinates.
struct Prepared {
    Point2 center;
    Quad q;
    XYXY envelope;
    double size;

    explicit Prepared(OBB b)
        : center{b.cx, b.cy}, q(corners({0, 0, b.w, b.h, b.angle})),
          envelope(obb_detail::extent(q)), size(area(b)) {}
};

// Sutherland-Hodgman on four half-planes. Each cut of a convex polygon
// adds at most one vertex. Boundary endpoints are emitted exactly once.
double shared_area(const Quad &a, const Quad &b, Vec2 offset) {
    std::array<Point2, 8> input{}, output{};
    std::copy(a.begin(), a.end(), input.begin());
    std::size_t n = 4;
    for (unsigned i = 0; i < 4 && n >= 3; ++i) {
        auto x = b[i] + offset, y = b[(i + 1) % 4] + offset;
        auto last = input[n - 1];
        auto prev = turn(x, y, last);
        std::size_t count = 0;
        for (std::size_t k = 0; k < n; ++k) {
            auto p = input[k];
            auto side = turn(x, y, p);
            if ((side > 0 && prev < 0) || (side < 0 && prev > 0)) {
                const auto t = prev / (prev - side);
                output.at(count++) = {double(std::lerp((long double)last.x, (long double)p.x, t)),
                                      double(std::lerp((long double)last.y, (long double)p.y, t))};
            }
            if (side >= 0) {
                output.at(count++) = p;
            }
            last = p;
            prev = side;
        }
        n = count;
        std::copy_n(output.begin(), n, input.begin());
    }
    long double sum = 0;
    for (std::size_t i = 2; i < n; ++i) {
        const auto p = input[i - 1] - input[0], q = input[i] - input[0];
        sum += static_cast<long double>(p.x) * q.y - static_cast<long double>(p.y) * q.x;
    }
    return static_cast<double>(std::abs(sum) / 2);
}

BoxOverlap compare(const Prepared &a, const Prepared &b) {
    const auto offset = b.center - a.center;
    if (a.center == b.center && a.q == b.q && a.size == b.size) {
        return {a.size, a.size, 1};
    }
    const auto [small, large] = std::minmax(a.size, b.size);
    double shared = 0;
    if (std::abs(offset.x) < a.envelope.x2 + b.envelope.x2 &&
        std::abs(offset.y) < a.envelope.y2 + b.envelope.y2) {
        // Keep the smaller operand at the origin to preserve thin intersections.
        shared = std::min(small, a.size <= b.size ? shared_area(a.q, b.q, offset)
                                                  : shared_area(b.q, a.q, offset * (-1)));
    }
    const auto total = large + (small - shared);
    if (!std::isfinite(total) || (shared > 0 && shared / total == 0)) {
        throw std::range_error("Box score out of range");
    }
    return {shared, total, shared / total};
}

} // namespace

BoxOverlap overlap(OBB a, OBB b) {
    return compare(Prepared(a), Prepared(b));
}

void overlap(std::span<const OBB> a, std::span<const OBB> b, std::span<BoxOverlap> out) {
    buf::check_batch(a, out);
    buf::check_batch(b, out);
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = overlap(a[i], b[i]);
    }
}

void overlap(OBB reference, std::span<const OBB> boxes, std::span<BoxOverlap> output) {
    buf::check_batch(boxes, output);
    const Prepared left(reference);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        output[i] = compare(left, Prepared(boxes[i]));
    }
}

void overlap_pairs(std::span<const OBB> a, std::span<const OBB> b, std::span<const BoxPair> pairs,
                   std::span<BoxOverlap> output) {
    buf::check_batch(pairs, output);
    buf::disjoint(a, output);
    buf::disjoint(b, output);
    for (std::size_t k = 0; k < pairs.size(); ++k) {
        const auto [i, j] = pairs[k];
        if (i >= a.size() || j >= b.size()) {
            throw std::out_of_range("Oriented box pair index outside input");
        }
        output[k] = overlap(a[i], b[j]);
    }
}

void overlap_block(std::span<const OBB> a, std::span<const OBB> b, std::span<BoxOverlap> output) {
    if ((!a.empty() && b.size() > std::numeric_limits<std::size_t>::max() / a.size()) ||
        output.size() != a.size() * b.size()) {
        throw std::invalid_argument("Output size does not match overlap block");
    }
    if (output.empty()) {
        return;
    }
    buf::disjoint(a, output);
    buf::disjoint(b, output);
    // Reuse a bounded tile of prepared columns across all rows.
    std::array<std::optional<Prepared>, 64> columns;
    for (std::size_t j = 0; j < b.size();) {
        const auto count = std::min(columns.size(), b.size() - j);
        for (std::size_t k = 0; k < count; ++k) {
            columns[k].emplace(b[j + k]);
        }
        for (std::size_t i = 0; i < a.size(); ++i) {
            const Prepared left(a[i]);
            for (std::size_t k = 0; k < count; ++k) {
                output[i * b.size() + j + k] = compare(left, *columns[k]);
            }
        }
        j += count;
    }
}

} // namespace didpix::geo
