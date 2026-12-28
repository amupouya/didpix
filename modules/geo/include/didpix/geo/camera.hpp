#pragma once

#include <cstdint>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/maps.hpp>

namespace didpix::geo {

enum class Lens : std::uint8_t { pinhole, brown, fisheye };

/// Brown coefficients are k1,k2,p1,p2,k3. Fisheye uses four even powers of
/// the incidence angle, k1..k4, with a zero fifth entry. Supply a calibrated
/// one-to-one field of view. Inversion throws domain_error on non-convergence.
struct Distortion {
    Lens lens = Lens::pinhole;
    std::array<double, 5> coefficients{};
};

/// Local camera coordinates use +Z forward. Projection is independent of
/// viewport bounds. Intrinsics and their inverse are prepared once per camera.
class Camera {
public:
    Camera(double fx, double fy, double cx, double cy, Distortion lens = {}, double skew = 0);

    /// Update the pixel transform without modifying the physical lens model.
    [[nodiscard]] Camera transformed(const Map2 &pixels) const;
    [[nodiscard]] const Map2 &intrinsics() const noexcept { return k_; }
    [[nodiscard]] Point2 distort(Point2 normalized) const;
    [[nodiscard]] Point2 undistort(Point2 distorted) const;

    /// Return no pixel at or behind the camera plane or on a projective horizon.
    [[nodiscard]] std::optional<Point2> project(Point3 local) const;
    void project(std::span<const Point3> input, std::span<std::optional<Point2>> output) const;

    /// Ray with z=1. The input pixel alone carries no depth information.
    [[nodiscard]] Vec3 ray(Point2 pixel) const;
    [[nodiscard]] Point3 back_project(Point2 pixel, double z) const;

    /// Back-project aligned depth samples. Missing, zero and nonfinite sensor values stay missing.
    void back_project(std::span<const Point2> pixels, std::span<const double> samples,
                      double meters_per_unit, std::span<std::optional<Point3>> output,
                      Presence valid = {}) const;
    [[nodiscard]] std::optional<Vec2> residual(Point3 local, Point2 observed) const;

private:
    Camera(Map2 matrix, Distortion lens);
    Map2 k_, inverse_;
    Distortion lens_;
};

/// Missing or nonpositive sensor samples produce no metric depth. An unknown
/// scale must never be treated as meters. Invalid calibration throws.
[[nodiscard]] std::optional<double> metric_depth(double sample, double meters_per_unit,
                                                 bool valid = true);
[[nodiscard]] std::optional<double> depth_from_disparity(double disparity, double focal_px,
                                                         double baseline_m);
[[nodiscard]] std::optional<double> disparity_from_depth(double depth_m, double focal_px,
                                                         double baseline_m);

/// Camera poses here are between right-handed metric frames. Rays with
/// insufficient parallax or negative depth have no triangulated point.
struct Triangulation {
    Point3 left;
    double ray_gap_m;
};

[[nodiscard]] std::optional<Triangulation>
triangulate(const Camera &left, Point2 a, const Camera &right, Point2 b, const Pose &left_to_right);
[[nodiscard]] std::optional<Point2> reproject(const Camera &source, Point2 p, double z_m,
                                              const Pose &source_to_target, const Camera &target);

/// Rotate rays into a common camera orientation with a horizontal baseline.
/// Both images must use the same output pinhole intrinsics for disparity.
struct Stereo {
    Rotation left, right;
    double baseline_m;
};

[[nodiscard]] Stereo rectify(const Pose &left_to_right);
[[nodiscard]] std::optional<Point2> rectify_pixel(const Camera &source, Point2 pixel,
                                                  Rotation rotation, const Camera &output);

} // namespace didpix::geo
