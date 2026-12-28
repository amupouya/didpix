#include "polys_backend.hpp"

#include <algorithm>
#include <limits>
#include <numeric>
#include <vector>

namespace didpix::geo {

namespace {

using namespace poly_detail;

// Translate far-away shapes and scale extreme spans by powers of two before
// GEOS forms squared lengths. Preserve the angle when mapping the result back.
struct Frame {
    double x, y;
    int exponent;

    static int local(double *px, double *py, void *data) {
        const auto &f = *static_cast<const Frame *>(data);
        *px = std::scalbn(*px - f.x, -f.exponent);
        *py = std::scalbn(*py - f.y, -f.exponent);
        return 1;
    }
};

std::optional<std::array<Point2, 4>> fit(Handle ctx, Geometry shape) {
    XYXY bounds{};
    if (!GEOSGeom_getExtent_r(ctx, shape.get(), &bounds.x1, &bounds.y1, &bounds.x2, &bounds.y2)) {
        throw std::runtime_error("Cannot measure fit input");
    }
    Frame f{std::midpoint(bounds.x1, bounds.x2), std::midpoint(bounds.y1, bounds.y2), 0};
    const auto radius =
        std::max({bounds.x2 - f.x, f.x - bounds.x1, bounds.y2 - f.y, f.y - bounds.y1});
    if (radius == 0) {
        return std::nullopt;
    }
    f.exponent = std::ilogb(radius);
    if (std::abs(f.exponent) > 200 || std::max(std::abs(f.x), std::abs(f.y)) > radius * 1024) {
        shape = own(ctx, GEOSGeom_transformXY_r(ctx, shape.get(), Frame::local, &f));
    } else {
        f = {};
    }

    // GEOS computes the convex hull, then scans it with rotating calipers.
    const auto rect = own(ctx, GEOSMinimumRotatedRectangle_r(ctx, shape.get()));
    const auto type = GEOSGeomTypeId_r(ctx, rect.get());
    if (type == GEOS_POINT || type == GEOS_LINESTRING) {
        return std::nullopt;
    }
    const auto *shell = type == GEOS_POLYGON ? GEOSGetExteriorRing_r(ctx, rect.get()) : nullptr;
    const auto *seq = shell ? GEOSGeom_getCoordSeq_r(ctx, shell) : nullptr;
    std::array<double, 10> xy{};
    unsigned count = 0;
    if (!seq || !GEOSCoordSeq_getSize_r(ctx, seq, &count) || count != 5 ||
        !GEOSCoordSeq_copyToBuffer_r(ctx, seq, xy.data(), 0, 0)) {
        throw std::runtime_error("Cannot read fitted rectangle");
    }
    std::array<Point2, 4> q;
    for (std::size_t i = 0; i < q.size(); ++i) {
        q[i] = {xy[2 * i], xy[2 * i + 1]};
    }
    for (auto &p : q) {
        p = {f.x + std::scalbn(p.x, f.exponent), f.y + std::scalbn(p.y, f.exponent)};
        if (!finite(p)) {
            throw std::range_error("Fitted rectangle is out of range");
        }
    }
    return q;
}

} // namespace

std::optional<std::array<Point2, 4>> minimum_rectangle(std::span<const Point2> points) {
    std::vector<double> xy;
    if (points.size() > std::numeric_limits<unsigned>::max() || points.size() > xy.max_size() / 2) {
        throw std::length_error("Too many points to fit");
    }
    xy.reserve(2 * points.size());
    for (const auto p : points) {
        require_finite(p);
        xy.push_back(p.x);
        xy.push_back(p.y);
    }
    if (points.size() < 3) {
        return std::nullopt;
    }

    // A single coordinate sequence has the same hull as the point set and
    // needs no separate geometry allocation per vertex.
    const auto ctx = poly_detail::context();
    auto *seq = GEOSCoordSeq_copyFromBuffer_r(ctx.get(), xy.data(),
                                              static_cast<unsigned>(points.size()), 0, 0);
    if (!seq) {
        throw std::runtime_error("Cannot copy fit coordinates");
    }
    return fit(ctx.get(), poly_detail::own(ctx.get(), GEOSGeom_createLineString_r(ctx.get(), seq)));
}

std::optional<std::array<Point2, 4>> minimum_rectangle(PolyView region) {
    if (region.empty()) {
        return std::nullopt;
    }
    const auto ctx = poly_detail::context();
    return fit(ctx.get(), poly_detail::checked(ctx.get(), region));
}

} // namespace didpix::geo
