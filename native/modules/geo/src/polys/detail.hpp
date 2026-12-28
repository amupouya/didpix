#pragma once

#include <didpix/geo/polys.hpp>
#include <geos_c.h>

#include <memory>
#include <stdexcept>

namespace didpix::geo::poly_detail {

using Handle = GEOSContextHandle_t;

// A reentrant context outlives every geometry created within the operation.
using Context = std::unique_ptr<GEOSContextHandle_HS, decltype(&GEOS_finish_r)>;
inline Context context() {
    Context ctx{GEOS_init_r(), GEOS_finish_r};
    if (!ctx)
        throw std::bad_alloc();
    return ctx;
}

struct Destroy {
    Handle ctx;
    void operator()(GEOSGeometry *p) const { GEOSGeom_destroy_r(ctx, p); }
};
using Geometry = std::unique_ptr<GEOSGeometry, Destroy>;

inline Geometry own(Handle ctx, GEOSGeometry *p) {
    if (!p)
        throw std::runtime_error("Polygon geometry operation failed");
    return Geometry{p, Destroy{ctx}};
}
inline bool predicate(char code) {
    if (code != 0 && code != 1)
        throw std::runtime_error("Polygon predicate failed");
    return code == 1;
}
inline std::span<const Point2> vertices(std::span<const Point2> ring) {
    if (ring.size() > 1 && ring.front() == ring.back())
        return ring.first(ring.size() - 1);
    return ring;
}

Geometry checked(Handle ctx, PolyView input);
void check_ring(std::span<const Point2> ring);
Winding direction(std::span<const Point2> open_ring);
double filled_area(PolyView input);
} // namespace didpix::geo::poly_detail
