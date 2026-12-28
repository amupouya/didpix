#include <didpix/buf/access.hpp>
#include "polys_ops.hpp"

#include <didpix/geo/coords.hpp>

namespace didpix::geo {

void locate(PolyView region, std::span<const Point2> points, std::span<Location> output) {
    using namespace poly_detail;
    buf::check_batch(points, output);
    const auto ctx = context();
    const auto geometry = checked(ctx.get(), region);
    const auto release = [&](const GEOSPreparedGeometry *p) {
        GEOSPreparedGeom_destroy_r(ctx.get(), p);
    };
    const std::unique_ptr<const GEOSPreparedGeometry, decltype(release)> prepared{
        GEOSPrepare_r(ctx.get(), geometry.get()), release};
    if (!prepared) {
        throw std::runtime_error("Cannot prepare polygon for point queries");
    }

    // The XY queries reuse the context's point storage across the batch.
    for (std::size_t i = 0; i < points.size(); ++i) {
        const auto p = points[i];
        require_finite(p);
        if (predicate(GEOSPreparedContainsXY_r(ctx.get(), prepared.get(), p.x, p.y))) {
            output[i] = Location::inside;
        } else if (predicate(GEOSPreparedIntersectsXY_r(ctx.get(), prepared.get(), p.x, p.y))) {
            output[i] = Location::boundary;
        } else {
            output[i] = Location::outside;
        }
    }
}

Location locate(PolyView region, Point2 point) {
    Location result;
    locate(region, {&point, 1}, {&result, 1});
    return result;
}

bool contains(PolyView region, Point2 point) {
    return locate(region, point) == Location::inside;
}

bool covers(PolyView region, Point2 point) {
    return locate(region, point) != Location::outside;
}

bool covers(PolyView region, PolyView candidate) {
    const auto ctx = poly_detail::context();
    const auto outer = poly_detail::checked(ctx.get(), region);
    const auto inner = poly_detail::checked(ctx.get(), candidate);
    return poly_detail::predicate(GEOSCovers_r(ctx.get(), outer.get(), inner.get()));
}

} // namespace didpix::geo
