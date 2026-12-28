#include <didpix/geo/frames.hpp>
#include <algorithm>

namespace didpix::geo {

Rotation::Rotation(double w, double x, double y, double z) : q_{w, x, y, z} {
    double scale = 0;
    for (double c : q_) {
        if (!std::isfinite(c)) {
            throw std::invalid_argument("Nonfinite quaternion");
        }
        scale = std::max(scale, std::abs(c));
    }
    if (scale == 0) {
        throw std::invalid_argument("Zero quaternion");
    }
    double sum = 0;
    for (double &c : q_) {
        c /= scale;
        sum += c * c;
    }
    const double factor = 1 / std::sqrt(sum);
    for (double &c : q_) {
        c *= factor;
    }
}

Vec3 Rotation::apply(Vec3 v) const {
    require_finite(Point3{v.x, v.y, v.z});
    const auto [w, x, y, z] = q_;
    const Vec3 axis{x, y, z};
    const auto u = cross(axis, v) * 2;
    const auto result = v + u * w + cross(axis, u);
    if (!finite(Point3{result.x, result.y, result.z})) {
        throw std::range_error("Rotation overflow");
    }
    return result;
}

Rotation axis_angle(Vec3 axis, double radians) {
    auto u = unit(axis) * std::sin(radians / 2);
    return {std::cos(radians / 2), u.x, u.y, u.z};
}

Rotation inverse(Rotation r) {
    auto [w, x, y, z] = r.quaternion();
    return {w, -x, -y, -z};
}

Rotation then(Rotation first, Rotation second) {
    auto [w, x, y, z] = first.quaternion();
    auto [a, b, c, d] = second.quaternion();
    return {a * w - b * x - c * y - d * z, a * x + b * w + c * z - d * y,
            a * y - b * z + c * w + d * x, a * z + b * y - c * x + d * w};
}

Rotation basis(Vec3 x, Vec3 y, Vec3 z) {
    constexpr double tol = 1e-10;
    if (std::abs(norm(x) - 1) > tol || std::abs(norm(y) - 1) > tol || std::abs(norm(z) - 1) > tol ||
        std::abs(dot(x, y)) > tol || norm(cross(x, y) - z) > tol) {
        throw std::invalid_argument("Basis must be right-handed and orthonormal");
    }
    // Use the largest quaternion component as the divisor near half turns.
    const double trace = x.x + y.y + z.z;
    if (trace > 0) {
        return {1 + trace, y.z - z.y, z.x - x.z, x.y - y.x};
    }
    if (x.x >= y.y && x.x >= z.z) {
        return {y.z - z.y, 1 + x.x - y.y - z.z, y.x + x.y, z.x + x.z};
    }
    if (y.y >= z.z) {
        return {z.x - x.z, y.x + x.y, 1 - x.x + y.y - z.z, z.y + y.z};
    }
    return {x.y - y.x, z.x + x.z, z.y + y.z, 1 - x.x - y.y + z.z};
}

Rotation slerp(Rotation a, Rotation b, double t) {
    if (!(t >= 0 && t <= 1)) {
        throw std::invalid_argument("Invalid rotation fraction");
    }
    auto p = a.quaternion(), q = b.quaternion();
    double d = 0;
    for (int i = 0; i < 4; ++i) {
        d += p[i] * q[i];
    }
    if (d < 0) {
        d = -d;
        for (auto &x : q) {
            x = -x;
        }
    }
    double left = 1 - t, right = t;
    if (d < 1 - 1e-12) {
        const double angle = std::acos(d), s = std::sin(angle);
        left = std::sin((1 - t) * angle) / s;
        right = std::sin(t * angle) / s;
    }
    for (int i = 0; i < 4; ++i) {
        p[i] = left * p[i] + right * q[i];
    }
    return {p[0], p[1], p[2], p[3]};
}

} // namespace didpix::geo
