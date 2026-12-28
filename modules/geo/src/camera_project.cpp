#include <didpix/geo/camera.hpp>
#include <didpix/buf/access.hpp>

namespace didpix::geo {

std::optional<Point2> Camera::project(Point3 p) const {
    require_finite(p);
    if (p.z <= 0) {
        return {};
    }
    auto q = map_point(k_, distort({p.x / p.z, p.y / p.z}));
    if (!q.side) {
        return {};
    }
    return q.point;
}

void Camera::project(std::span<const Point3> input, std::span<std::optional<Point2>> output) const {
    buf::check_batch(input, output);
    for (std::size_t i = 0; i < input.size(); ++i) {
        output[i] = project(input[i]);
    }
}

Vec3 Camera::ray(Point2 pixel) const {
    auto q = map_point(inverse_, pixel);
    if (!q.side) {
        throw std::domain_error("Pixel on horizon");
    }
    auto p = undistort(q.point);
    return {p.x, p.y, 1};
}

Point3 Camera::back_project(Point2 p, double z) const {
    if (!(z > 0 && std::isfinite(z))) {
        throw std::invalid_argument("Invalid optical depth");
    }
    auto q = Point3{} + ray(p) * z;
    if (!finite(q)) {
        throw std::range_error("Back projection overflow");
    }
    return q;
}

void Camera::back_project(std::span<const Point2> pixels, std::span<const double> samples,
                          double scale, std::span<std::optional<Point3>> output,
                          Presence valid) const {
    buf::check_batch(pixels, output);
    buf::check_batch(samples, output);
    check_presence(valid, samples.size());
    buf::disjoint(valid, output);
    if (!(scale > 0 && std::isfinite(scale))) {
        throw std::invalid_argument("Metric scale required");
    }
    for (std::size_t i = 0; i < samples.size(); ++i) {
        auto z = metric_depth(samples[i], scale, present(valid, i));
        if (z) {
            output[i] = back_project(pixels[i], *z);
        } else {
            output[i].reset();
        }
    }
}

std::optional<Vec2> Camera::residual(Point3 p, Point2 observed) const {
    require_finite(observed);
    auto q = project(p);
    if (!q) {
        return {};
    }
    return *q - observed;
}

std::optional<double> metric_depth(double sample, double scale, bool valid) {
    if (!(scale > 0 && std::isfinite(scale))) {
        throw std::invalid_argument("Metric scale required");
    }
    if (!valid || !std::isfinite(sample) || sample <= 0) {
        return {};
    }
    auto z = sample * scale;
    if (!std::isfinite(z) || !z) {
        throw std::range_error("Depth out of range");
    }
    return z;
}

std::optional<double> depth_from_disparity(double d, double f, double b) {
    if (!(f > 0 && b > 0 && std::isfinite(f) && std::isfinite(b))) {
        throw std::invalid_argument("Invalid stereo calibration");
    }
    if (!(d > 0 && std::isfinite(d))) {
        return {};
    }
    const auto v = static_cast<double>(static_cast<long double>(f) * b / d);
    if (!std::isfinite(v) || !v) {
        throw std::range_error("Stereo value out of range");
    }
    return v;
}

std::optional<double> disparity_from_depth(double z, double f, double b) {
    // Both conversions use the same reciprocal relation, z * disparity = f * baseline.
    return depth_from_disparity(z, f, b);
}

} // namespace didpix::geo
