#include <didpix/geo/pred.hpp>
#include "pred_determinant.hpp"

namespace didpix::geo {

long double turn(Point2 a, Point2 b, Point2 c) {
    require_finite(a);
    require_finite(b);
    require_finite(c);

    // Coincident vertices have exactly zero orientation regardless of the scale of the other
    // coordinates.
    if (a == b || b == c || c == a) {
        return 0;
    }
    return pred_detail::determinant<2>(std::array{a.x, a.y, b.x, b.y, c.x, c.y}, [](const auto &v) {
        return (v[2] - v[0]) * (v[5] - v[1]) - (v[3] - v[1]) * (v[4] - v[0]);
    });
}

int orientation(Point2 a, Point2 b, Point2 c) {
    const auto det = turn(a, b, c);
    return (det > 0) - (det < 0);
}

int side(Point3 a, Point3 b, Point3 c, Point3 d) {
    require_finite(a);
    require_finite(b);
    require_finite(c);
    require_finite(d);
    const auto det = pred_detail::determinant<3>(
        std::array{a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z, d.x, d.y, d.z}, [](const auto &v) {
            const auto x = v[3] - v[0], y = v[4] - v[1], z = v[5] - v[2];
            const auto u = v[6] - v[0], w = v[7] - v[1], k = v[8] - v[2];
            const auto p = v[9] - v[0], q = v[10] - v[1], r = v[11] - v[2];
            return x * (w * r - k * q) - y * (u * r - k * p) + z * (u * q - w * p);
        });
    return (det > 0) - (det < 0);
}

bool collinear(Point2 a, Point2 b, Point2 c) {
    return orientation(a, b, c) == 0;
}

bool collinear(Point3 a, Point3 b, Point3 c) {
    require_finite(a);
    require_finite(b);
    require_finite(c);
    return orientation({a.x, a.y}, {b.x, b.y}, {c.x, c.y}) == 0 &&
           orientation({a.x, a.z}, {b.x, b.z}, {c.x, c.z}) == 0 &&
           orientation({a.y, a.z}, {b.y, b.z}, {c.y, c.z}) == 0;
}

bool coplanar(Point3 a, Point3 b, Point3 c, Point3 d) {
    return side(a, b, c, d) == 0;
}

bool right_angle(Point2 a, Point2 vertex, Point2 b) {
    require_finite(a);
    require_finite(b);
    require_finite(vertex);
    if (a == vertex || b == vertex) {
        return false;
    }
    return pred_detail::determinant<2>(
               std::array{vertex.x, vertex.y, a.x, a.y, b.x, b.y}, [](const auto &v) {
                   return (v[2] - v[0]) * (v[4] - v[0]) + (v[3] - v[1]) * (v[5] - v[1]);
               }) == 0;
}

} // namespace didpix::geo
