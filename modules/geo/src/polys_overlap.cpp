#include "polys_ops.hpp"

#include <didpix/buf/access.hpp>

#include <algorithm>
#include <cmath>

namespace didpix::geo {

namespace {

using namespace poly_detail;

Region region(Handle ctx, PolyView input) {
    return {checked(ctx, input), filled_area(input)};
}

} // namespace

PolyOverlap poly_detail::score(Handle ctx, const Region &a, const Region &b) {
    const auto [smaller, larger] = std::minmax(a.area, b.area);
    if (larger == 0) {
        return {0, 0, std::nullopt};
    }
    if (smaller == 0) {
        return {0, larger, 0};
    }
    // Equal regions can have different ring starts or winding. Avoid rounding
    // their area a second time through an overlay with reordered vertices.
    if (smaller == larger && predicate(GEOSEquals_r(ctx, a.geometry.get(), b.geometry.get()))) {
        return {smaller, larger, 1};
    }

    const auto common = own(ctx, GEOSIntersection_r(ctx, a.geometry.get(), b.geometry.get()));
    double shared;
    if (!GEOSArea_r(ctx, common.get(), &shared)) {
        throw std::runtime_error("Cannot measure polygon intersection");
    }
    if (!std::isfinite(shared) || shared < 0 ||
        (shared == 0 && !predicate(GEOSisEmpty_r(ctx, common.get())) &&
         GEOSGeom_getDimensions_r(ctx, common.get()) == 2)) {
        throw std::range_error("Polygon intersection area is not representable");
    }
    // A different vertex order can change the last bit of the computed area.
    if (shared > smaller) {
        const auto &small = a.area <= b.area ? a : b;
        const auto &large = a.area <= b.area ? b : a;
        if (!predicate(GEOSCovers_r(ctx, large.geometry.get(), small.geometry.get()))) {
            throw std::range_error("Polygon intersection exceeds operand area");
        }
        shared = smaller;
    }
    const double total = larger + (smaller - shared);
    const double iou = shared / total;
    if (!std::isfinite(total) || (shared > 0 && iou == 0)) {
        throw std::range_error("Polygon overlap is not representable");
    }
    return {shared, total, iou};
}

PolyOverlap overlap(PolyView a, PolyView b) {
    const auto ctx = poly_detail::context();
    return score(ctx.get(), region(ctx.get(), a), region(ctx.get(), b));
}

void overlap(std::span<const Polys> a, std::span<const Polys> b, std::span<PolyOverlap> output) {
    buf::check_batch(a, output);
    buf::check_batch(b, output);
    const auto ctx = poly_detail::context();
    for (std::size_t i = 0; i < output.size(); ++i) {
        output[i] = score(ctx.get(), region(ctx.get(), a[i]), region(ctx.get(), b[i]));
    }
}

void overlap(PolyView reference, std::span<const Polys> candidates, std::span<PolyOverlap> output) {
    buf::check_batch(candidates, output);
    buf::disjoint(reference, output);
    const auto ctx = poly_detail::context();
    const auto ref = region(ctx.get(), reference);
    for (std::size_t i = 0; i < output.size(); ++i) {
        output[i] = score(ctx.get(), ref, region(ctx.get(), candidates[i]));
    }
}

} // namespace didpix::geo
