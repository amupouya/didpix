#include "detail.hpp"

#include "common/polygon.hpp"

#include <limits>

namespace didpix::geo {
namespace {
using namespace poly_detail;

// Delay GEOS construction until two envelopes overlap. A repeated reference
// keeps its geometry for the entire row, including across disjoint candidates.
struct Prepared {
    Point2 center;
    Quad q;
    XYXY envelope;
    Region region;

    Prepared(Handle ctx, OBB box)
        : center{box.cx, box.cy}, q(corners({0, 0, box.w, box.h, box.angle})),
          envelope(obb_detail::extent(q)), region{Geometry{nullptr, Destroy{ctx}}, area(box)} {}

    const Region &get(Handle ctx, Point2 offset) {
        if (!region.geometry) {
            std::array<double, 10> xy;
            for (std::size_t i = 0; i < 5; ++i) {
                xy[2 * i] = offset.x + q[i % 4].x;
                xy[2 * i + 1] = offset.y + q[i % 4].y;
            }
            auto *seq = GEOSCoordSeq_copyFromBuffer_r(ctx, xy.data(), 5, 0, 0);
            if (!seq)
                throw std::runtime_error("Cannot copy rectangle coordinates");
            auto shell = own(ctx, GEOSGeom_createLinearRing_r(ctx, seq));
            region.geometry = own(ctx, GEOSGeom_createPolygon_r(ctx, shell.release(), nullptr, 0));
        }
        return region;
    }
};

BoxOverlap compare(Handle ctx, Prepared &a, Prepared &b) {
    // Work in the reference frame so a large common translation cannot round
    // two different side lengths to the same pair of world coordinates.
    const Point2 offset{b.center.x - a.center.x, b.center.y - a.center.y};
    if (a.center == b.center && a.q == b.q && a.region.area == b.region.area)
        return {a.region.area, a.region.area, 1};
    if (std::abs(offset.x) >= a.envelope.x2 + b.envelope.x2 ||
        std::abs(offset.y) >= a.envelope.y2 + b.envelope.y2) {
        const double total = a.region.area + b.region.area;
        if (!std::isfinite(total))
            throw std::range_error("Oriented box union is out of range");
        return {0, total, 0};
    }
    const auto result = score(ctx, a.get(ctx, {}), b.get(ctx, offset));
    return {result.intersection_area, result.union_area, result.iou.value()};
}

BoxOverlap pair_score(Handle ctx, OBB a, OBB b) {
    Prepared left(ctx, a), right(ctx, b);
    return compare(ctx, left, right);
}

void row(Handle ctx, OBB reference, std::span<const OBB> boxes, std::span<BoxOverlap> output) {
    Prepared left(ctx, reference);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        Prepared right(ctx, boxes[i]);
        output[i] = compare(ctx, left, right);
    }
}
} // namespace

BoxOverlap overlap(OBB a, OBB b) {
    const auto ctx = poly_detail::context();
    return pair_score(ctx.get(), a, b);
}
void overlap(std::span<const OBB> a, std::span<const OBB> b, std::span<BoxOverlap> output) {
    detail::check_batch(a, output);
    detail::check_batch(b, output);
    const auto ctx = poly_detail::context();
    for (std::size_t i = 0; i < output.size(); ++i)
        output[i] = pair_score(ctx.get(), a[i], b[i]);
}
void overlap(OBB reference, std::span<const OBB> boxes, std::span<BoxOverlap> output) {
    detail::check_batch(boxes, output);
    const auto ctx = poly_detail::context();
    row(ctx.get(), reference, boxes, output);
}
void overlap_pairs(std::span<const OBB> a, std::span<const OBB> b, std::span<const BoxPair> pairs,
                   std::span<BoxOverlap> output) {
    detail::check_batch(pairs, output);
    detail::disjoint(a, output);
    detail::disjoint(b, output);
    const auto ctx = poly_detail::context();
    for (std::size_t k = 0; k < pairs.size(); ++k) {
        const auto [i, j] = pairs[k];
        if (i >= a.size() || j >= b.size())
            throw std::out_of_range("Oriented box pair index outside input");
        output[k] = pair_score(ctx.get(), a[i], b[j]);
    }
}
void overlap_block(std::span<const OBB> a, std::span<const OBB> b, std::span<BoxOverlap> output) {
    if ((!a.empty() && b.size() > std::numeric_limits<std::size_t>::max() / a.size()) ||
        output.size() != a.size() * b.size())
        throw std::invalid_argument("Output size does not match overlap block");
    if (output.empty())
        return;
    detail::disjoint(a, output);
    detail::disjoint(b, output);
    const auto ctx = poly_detail::context();
    for (std::size_t i = 0; i < a.size(); ++i)
        row(ctx.get(), a[i], b, output.subspan(i * b.size(), b.size()));
}
} // namespace didpix::geo
