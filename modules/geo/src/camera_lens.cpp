#include <didpix/geo/camera.hpp>
#include <algorithm>
#include <numbers>

namespace didpix::geo {

namespace {

// Value and symmetric Jacobian for Brown-Conrady at the current normalized point.
struct Sample {
    Point2 value;
    double xx, xy, yy;
};

Sample brown(Point2 p, const std::array<double, 5> &k) {
    const auto [x, y] = p;
    const auto [a, b, u, v, c] = k;
    const double r = x * x + y * y, f = 1 + r * (a + r * (b + r * c)),
                 g = 2 * (a + r * (2 * b + 3 * c * r));
    return {
        {x * f + 2 * u * x * y + v * (r + 2 * x * x), y * f + u * (r + 2 * y * y) + 2 * v * x * y},
        f + x * x * g + 2 * u * y + 6 * v * x,
        x * y * g + 2 * u * x + 2 * v * y,
        f + y * y * g + 6 * u * y + 2 * v * x};
}

double radius(double theta, const std::array<double, 5> &k) {
    const double s = theta * theta;
    return theta * (1 + s * (k[0] + s * (k[1] + s * (k[2] + s * k[3]))));
}

Point2 radial(Point2 p, double factor) {
    Point2 result{p.x * factor, p.y * factor};
    if (!finite(result)) {
        throw std::range_error("Lens coordinates overflow");
    }
    return result;
}

} // namespace

Camera::Camera(Map2 matrix, Distortion lens) : k_(matrix), inverse_(inverse(k_)), lens_(lens) {
    const auto model = lens.lens;
    if (model != Lens::pinhole && model != Lens::brown && model != Lens::fisheye) {
        throw std::invalid_argument("Unknown lens");
    }
    for (auto c : lens.coefficients) {
        if (!std::isfinite(c) || (model == Lens::pinhole && c != 0)) {
            throw std::invalid_argument("Invalid lens coefficients");
        }
    }
    if (model == Lens::fisheye && lens.coefficients[4] != 0) {
        throw std::invalid_argument("Fisheye takes four coefficients");
    }
}

Camera::Camera(double fx, double fy, double cx, double cy, Distortion lens, double skew)
    : Camera(Map2({fx, skew, cx, 0, fy, cy, 0, 0, 1}), lens) {
    if (!(fx > 0 && fy > 0)) {
        throw std::invalid_argument("Focal lengths must be positive");
    }
}

Camera Camera::transformed(const Map2 &pixels) const {
    return Camera(then(k_, pixels), lens_);
}

Point2 Camera::distort(Point2 p) const {
    require_finite(p);
    if (lens_.lens == Lens::pinhole) {
        return p;
    }
    const auto &k = lens_.coefficients;
    if (lens_.lens == Lens::brown) {
        auto value = brown(p, k).value;
        if (!finite(value)) {
            throw std::range_error("Distortion overflow");
        }
        return value;
    }
    const double r = std::hypot(p.x, p.y);
    if (!std::isfinite(r)) {
        throw std::range_error("Radial distance overflow");
    }
    return r == 0 ? p : radial(p, radius(std::atan(r), k) / r);
}

Point2 Camera::undistort(Point2 p) const {
    require_finite(p);
    if (lens_.lens == Lens::pinhole) {
        return p;
    }
    const auto &k = lens_.coefficients;
    if (lens_.lens == Lens::fisheye) {
        const double r = std::hypot(p.x, p.y);
        if (r == 0) {
            return p;
        }
        double lo = 0, hi = std::numbers::pi / 2;
        if (!(r < radius(hi, k))) {
            throw std::domain_error("Outside forward fisheye field");
        }
        // Safeguarded Newton steps keep the angle on the forward hemisphere.
        double theta = std::min(r, hi);
        for (int i = 0; i < 56; ++i) {
            const auto e = radius(theta, k) - r;
            if (std::abs(e) <= 1e-14 * r) {
                return radial(p, std::tan(theta) / r);
            }
            if (e > 0) {
                hi = theta;
            } else {
                lo = theta;
            }
            const auto s = theta * theta;
            const auto slope = 1 + s * (3 * k[0] + s * (5 * k[1] + s * (7 * k[2] + s * 9 * k[3])));
            const auto next = slope > 0 ? theta - e / slope : lo;
            theta = next > lo && next < hi ? next : (lo + hi) / 2;
        }
    } else {
        auto x = p;
        for (int i = 0; i < 24; ++i) {
            const auto a = brown(x, k);
            const auto e = a.value - p;
            if (std::max(std::abs(e.x), std::abs(e.y)) <= 1e-14) {
                return x;
            }
            const auto det = a.xx * a.yy - a.xy * a.xy;
            if (!(det > 0 && std::isfinite(det))) {
                break;
            }
            x.x -= (a.yy * e.x - a.xy * e.y) / det;
            x.y -= (a.xx * e.y - a.xy * e.x) / det;
        }
    }
    throw std::domain_error("Distortion has no stable inverse at this pixel");
}

} // namespace didpix::geo
