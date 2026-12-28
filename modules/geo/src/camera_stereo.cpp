#include <didpix/geo/camera.hpp>

namespace didpix::geo {

namespace {

void require_metric(const Pose &pose) {
    for (auto f : {pose.source(), pose.target()}) {
        if (f.hand != Hand::right || f.meters_per_unit != 1) {
            throw std::invalid_argument("Expected metric camera frames");
        }
    }
}

} // namespace

std::optional<Point2> reproject(const Camera &source, Point2 p, double z, const Pose &pose,
                                const Camera &target) {
    require_metric(pose);
    return target.project(pose.apply(source.back_project(p, z)));
}

std::optional<Triangulation> triangulate(const Camera &left, Point2 a, const Camera &right,
                                         Point2 b, const Pose &pose) {
    require_metric(pose);
    const auto back = inverse(pose);
    const auto center = back.translation(), u = unit(left.ray(a)),
               v = unit(back.rotation().apply(right.ray(b)));
    // Intersect in least squares by minimizing the gap of the two forward rays.
    const auto n = cross(u, v);
    const double d = dot(n, n);
    if (d <= 1e-14) {
        return {};
    }
    const double s = dot(cross(center, v), n) / d, t = dot(cross(center, u), n) / d;
    if (s <= 0 || t <= 0) {
        return {};
    }
    auto p = u * s, q = center + v * t;
    const auto mid = Point3{} + p * .5 + q * .5;
    if (mid.z <= 0 || pose.apply(mid).z <= 0) {
        return {};
    }
    return Triangulation{mid, norm(p - q)};
}

Stereo rectify(const Pose &pose) {
    require_metric(pose);
    const auto back = inverse(pose);
    const auto x = unit(back.translation());
    const auto y = unit(cross(Vec3{0, 0, 1} + back.rotation().z_axis(), x));
    const auto left = inverse(basis(x, y, cross(x, y)));
    return {left, then(back.rotation(), left), norm(back.translation())};
}

std::optional<Point2> rectify_pixel(const Camera &source, Point2 p, Rotation r,
                                    const Camera &output) {
    return output.project(Point3{} + r.apply(source.ray(p)));
}

} // namespace didpix::geo
