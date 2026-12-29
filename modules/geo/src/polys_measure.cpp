#include "polys_ops.hpp"

#include <cmath>
#include <limits>

namespace didpix::geo {

namespace poly_detail {
namespace {

double representable(long double value) {
    if (!std::isfinite(value) || std::abs(value) > std::numeric_limits<double>::max() ||
        (value != 0 && static_cast<double>(value) == 0)) {
        throw std::range_error("Polygon measurement is not representable");
    }
    return static_cast<double>(value);
}

// Twice the signed area and the area-weighted first moments.
struct Moments {
    long double weight = 0, x = 0, y = 0;
};

// Translate before forming cross products to retain small shapes at large offsets.
// Area-only queries share the same arithmetic without computing a centroid.
template <bool centroid>
Moments integrate(std::span<const Point2> ring) {
    const auto v = vertices(ring);
    const long double ax = v.front().x, ay = v.front().y;
    Moments sum;
    for (std::size_t i = 2; i < v.size(); ++i) {
        const auto px = v[i - 1].x - ax, py = v[i - 1].y - ay;
        const auto qx = v[i].x - ax, qy = v[i].y - ay;
        const auto cross = px * qy - py * qx;
        sum.weight += cross;
        if constexpr (centroid) {
            sum.x += (px + qx) * cross;
            sum.y += (py + qy) * cross;
        }
    }
    if (sum.weight == 0) {
        throw std::range_error("Ring area lost precision");
    }
    return sum;
}

template <bool centroid>
Moments accumulate(PolyView input, Point2 origin) {
    Moments sum;
    auto add = [&](const Ring &ring, bool hole) {
        const auto m = integrate<centroid>(ring);
        const int sign = (m.weight < 0) == hole ? 1 : -1;
        sum.weight += sign * m.weight;
        if constexpr (centroid) {
            // Move each ring's local moments to the same origin before combining.
            const long double ax = ring.front().x, ay = ring.front().y;
            sum.x += sign * (m.x / 3 + (ax - origin.x) * m.weight);
            sum.y += sign * (m.y / 3 + (ay - origin.y) * m.weight);
        }
    };
    for (const auto &part : input) {
        add(part.shell, false);
        for (const auto &hole : part.holes) {
            add(hole, true);
        }
    }
    if (!input.empty() && sum.weight <= 0) {
        throw std::range_error("Polygon area lost precision");
    }
    return sum;
}

} // namespace

double filled_area(PolyView input) {
    return representable(accumulate<false>(input, {}).weight / 2);
}

} // namespace poly_detail

double signed_area(std::span<const Point2> ring) {
    poly_detail::check_ring(ring);
    return poly_detail::representable(poly_detail::integrate<false>(ring).weight / 2);
}

double area(PolyView input) {
    const auto ctx = poly_detail::context();
    poly_detail::checked(ctx.get(), input);
    return poly_detail::filled_area(input);
}

PolyMetrics measure(PolyView input) {
    using namespace poly_detail;
    if (input.empty()) {
        return {};
    }
    const auto ctx = context();
    const auto geom = checked(ctx.get(), input);
    const auto origin = input.front().shell.front();
    const auto sum = accumulate<true>(input, origin);
    XYXY bounds{};
    double perimeter;
    if (!GEOSGeom_getExtent_r(ctx.get(), geom.get(), &bounds.x1, &bounds.y1, &bounds.x2,
                              &bounds.y2) ||
        !GEOSLength_r(ctx.get(), geom.get(), &perimeter)) {
        throw std::runtime_error("Cannot measure polygon extent or perimeter");
    }
    if (!std::isfinite(perimeter) || perimeter <= 0) {
        throw std::range_error("Polygon perimeter is not representable");
    }
    const Point2 center{representable(origin.x + sum.x / sum.weight),
                        representable(origin.y + sum.y / sum.weight)};
    return {representable(sum.weight / 2), perimeter, center, bounds};
}

} // namespace didpix::geo
