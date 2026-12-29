#pragma once

#include "paths_ops.hpp"
#include <limits>
#include <type_traits>

namespace didpix::geo::path_detail {

// Widen differences before arithmetic. Planar values have a zero z component.
struct Vec {
    long double x, y, z;
};

inline Vec vec(Point2 p) {
    return {p.x, p.y, 0};
}

inline Vec vec(Point3 p) {
    return {p.x, p.y, p.z};
}

inline Vec operator-(Vec a, Vec b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vec operator/(Vec a, long double s) {
    return {a.x / s, a.y / s, a.z / s};
}

inline long double dot(Vec a, Vec b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline long double magnitude(Vec v) {
    return std::hypot(v.x, v.y, v.z);
}

inline long double scale(Vec v) {
    return std::max({std::abs(v.x), std::abs(v.y), std::abs(v.z)});
}

inline double narrow(long double value) {
    if (!std::isfinite(value) || std::abs(value) > std::numeric_limits<double>::max()) {
        throw std::range_error("Path result is outside double range");
    }
    const double result = static_cast<double>(value);
    if (result == 0 && value != 0) {
        throw std::range_error("Path result underflow");
    }
    return result;
}

template <class Point>
Point point(Vec v) {
    if constexpr (std::is_same_v<Point, Point2>) {
        return {narrow(v.x), narrow(v.y)};
    } else {
        return {narrow(v.x), narrow(v.y), narrow(v.z)};
    }
}

inline Vec at(Vec a, Vec b, long double t) {
    if (t == 0) {
        return a;
    }
    if (t == 1) {
        return b;
    }
    return {std::lerp(a.x, b.x, t), std::lerp(a.y, b.y, t), std::lerp(a.z, b.z, t)};
}

struct Foot {
    Vec point;
    long double t, distance;
};

template <class Segment, class Point>
Foot project_to(Segment s, Point query, bool line = false) {
    const auto a = vec(s.a), b = vec(s.b), q = vec(query);
    const auto size = scale(b - a);
    if (size == 0) {
        if (line) {
            throw std::invalid_argument("A line needs two distinct points");
        }
        return {a, 0, magnitude(q - a)};
    }
    // Normalize the direction before squaring to handle tiny and huge edges.
    const auto u = (b - a) / size;
    long double t = dot(q - a, u) / dot(u, u) / size;
    if (!line) {
        t = std::clamp(t, 0.L, 1.L);
    }
    const Vec foot = at(a, b, t);
    return {foot, t, magnitude(q - foot)};
}

} // namespace didpix::geo::path_detail
