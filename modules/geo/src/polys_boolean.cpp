#include "polys_ops.hpp"

#include <didpix/geo/coords.hpp>

#include <algorithm>
#include <tuple>

namespace didpix::geo {

namespace {

using namespace poly_detail;

bool less_point(Point2 a, Point2 b) {
    return std::tie(a.x, a.y) < std::tie(b.x, b.y);
}

bool less_ring(const Ring &a, const Ring &b) {
    return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), less_point);
}

// GEOS may return a mix of areas and lower-dimensional contacts.
// Copy only polygon components while the parent geometry owns the borrowed rings.
struct Reader {
    Handle ctx;
    std::vector<double> buffer;
    Polys result;

    Ring read(const GEOSGeometry *boundary, Winding order) {
        const auto *seq = boundary ? GEOSGeom_getCoordSeq_r(ctx, boundary) : nullptr;
        unsigned n = 0;
        if (!seq || !GEOSCoordSeq_getSize_r(ctx, seq, &n) || n < 4) {
            throw std::runtime_error("Missing polygon boundary");
        }
        buffer.resize(std::size_t{n} * 2);
        if (!GEOSCoordSeq_copyToBuffer_r(ctx, seq, buffer.data(), 0, 0)) {
            throw std::runtime_error("Cannot read polygon coordinates");
        }
        Ring ring;
        ring.reserve(n - 1);
        for (std::size_t i = 0; i < n - 1; ++i) {
            const Point2 p{buffer[2 * i], buffer[2 * i + 1]};
            if (!finite(p)) {
                throw std::range_error("Nonfinite polygon result");
            }
            ring.push_back(p);
        }
        if (direction(ring) != order) {
            std::reverse(ring.begin(), ring.end());
        }
        std::rotate(ring.begin(), std::min_element(ring.begin(), ring.end(), less_point),
                    ring.end());
        return ring;
    }

    void append(const GEOSGeometry *g) {
        if (!g) {
            throw std::runtime_error("Missing polygon component");
        }
        if (predicate(GEOSisEmpty_r(ctx, g))) {
            return;
        }
        const int type = GEOSGeomTypeId_r(ctx, g);
        if (type == GEOS_POLYGON) {
            const int n = GEOSGetNumInteriorRings_r(ctx, g);
            if (n < 0) {
                throw std::runtime_error("Cannot count polygon holes");
            }
            Polygon part{read(GEOSGetExteriorRing_r(ctx, g), Winding::counterclockwise), {}};
            part.holes.reserve(n);
            for (int i = 0; i < n; ++i) {
                part.holes.push_back(read(GEOSGetInteriorRingN_r(ctx, g, i), Winding::clockwise));
            }
            std::sort(part.holes.begin(), part.holes.end(), less_ring);
            result.push_back(std::move(part));
        } else if (type == GEOS_MULTIPOLYGON || type == GEOS_GEOMETRYCOLLECTION) {
            const int n = GEOSGetNumGeometries_r(ctx, g);
            if (n < 0) {
                throw std::runtime_error("Cannot count polygon components");
            }
            for (int i = 0; i < n; ++i) {
                append(GEOSGetGeometryN_r(ctx, g, i));
            }
        } else if (type < 0) {
            throw std::runtime_error("Cannot identify polygon result");
        }
    }
};

Polys extract(Handle ctx, Geometry geometry) {
    Reader reader{ctx, {}, {}};
    reader.append(geometry.get());
    std::sort(reader.result.begin(), reader.result.end(),
              [](const Polygon &a, const Polygon &b) { return less_ring(a.shell, b.shell); });
    return std::move(reader.result);
}

Polys combine(PolyView a, PolyView b, decltype(&GEOSIntersection_r) operation) {
    const auto ctx = context();
    const auto left = checked(ctx.get(), a);
    const auto right = checked(ctx.get(), b);
    return extract(ctx.get(), own(ctx.get(), operation(ctx.get(), left.get(), right.get())));
}

} // namespace

Polys intersection(PolyView a, PolyView b) {
    return combine(a, b, GEOSIntersection_r);
}

Polys unite(PolyView a, PolyView b) {
    return combine(a, b, GEOSUnion_r);
}

Polys difference(PolyView a, PolyView b) {
    return combine(a, b, GEOSDifference_r);
}

Polys symmetric_difference(PolyView a, PolyView b) {
    return combine(a, b, GEOSSymDifference_r);
}

Polys clip(PolyView input, XYXY window) {
    BoxCheck check;
    validate({&window, 1}, {&check, 1});
    if (check.issue != BoxIssue::none) {
        throw std::invalid_argument("Invalid polygon clip window");
    }
    const auto ctx = poly_detail::context();
    const auto region = poly_detail::checked(ctx.get(), input);
    const auto rect =
        poly_detail::own(ctx.get(), GEOSGeom_createRectangle_r(ctx.get(), window.x1, window.y1,
                                                               window.x2, window.y2));
    // Full intersection preserves topology when the window splits a shell or opens a hole.
    return extract(
        ctx.get(),
        poly_detail::own(ctx.get(), GEOSIntersection_r(ctx.get(), region.get(), rect.get())));
}

} // namespace didpix::geo
