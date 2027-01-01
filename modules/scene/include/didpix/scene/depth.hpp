#pragma once

/// @file
/// @brief Depth interpretation, metric back-projection and target-view registration.

#include <didpix/scene/calib.hpp>
#include <didpix/mask/dense.hpp>
#include <didpix/tensor/view.hpp>
#include <variant>
#include <vector>

namespace didpix::scene {

/// Scale a raw sample directly to meters.
struct Metric {
    double meters_per_unit;
};

/// Convert encoded stereo disparity using a focal length in pixels and a metric baseline.
struct Disparity {
    double focal_px, baseline_m, pixels_per_unit = 1;
};

/// Preserve relative depth without assigning an unsupported metric scale.
struct Relative {};

/// Borrow raw [height,width] axial measurements (u8,u16,i16,i32,f16,
/// f32 or f64), optional binary validity and normalized confidence.
/// Relative samples stay available but cannot produce metric geometry.
struct Depth {
    Source source;
    tensor::View raw;
    std::variant<Metric, Disparity, Relative> model;
    std::optional<mask::Dense> valid = {};
    std::optional<buf::View<const float, 2>> confidence = {};
};

/// Keep raw evidence and confidence separate from optional physical depth.
struct Reading {
    double raw;
    bool valid;
    std::optional<double> meters;
    std::optional<float> confidence;
};

/// Row-major output for a two-dimensional window. Missing measurements
/// keep their slots. Discard partial results after an error or cancellation.
void read_depth(const Depth &input, mask::Window region, std::span<Reading> out,
                const std::stop_token &stop = {});

/// Back-project a depth window to camera coordinates with one slot per pixel.
void unproject(const Depth &input, mask::Window region, const Optics &optics,
               std::span<std::optional<geo::Point3>> out, const std::stop_token &stop = {});

/// Disjoint row-major planes, one value per requested pixel. Missing metres
/// and absent confidence are NaN. Relative depth still has raw validity.
struct DepthPlanes {
    std::span<double> raw;
    std::span<std::uint8_t> valid;
    std::span<double> meters, confidence;
};

/// Interleaved XYZ in metres and one validity byte per pixel. Invalid
/// coordinates are NaN. Output spans must be disjoint from all inputs.
struct DepthPoints {
    std::span<double> xyz;
    std::span<std::uint8_t> valid;
};

/// Write directly into caller-owned arrays. Discard partial output on failure.
void read_depth_into(const Depth &input, mask::Window region, DepthPlanes out,
                     const std::stop_token &stop = {});

/// One-shot back-projection without constructing a camera-wide lookup table.
void unproject_into(const Depth &input, mask::Window region, const Optics &optics, DepthPoints out,
                    const std::stop_token &stop = {});

/// Immutable unit-Z rays for repeated frames with fixed calibration. Prepare
/// again after changing the lens, intrinsics or extent. Every pixel must have
/// an invertible ray. Storage is two doubles per pixel, bounded before allocation.
class DepthRays {
public:
    DepthRays(const Optics &optics, std::size_t max_pixels, const std::stop_token &stop = {});

    [[nodiscard]] geo::Extent2 size() const noexcept { return size_; }

    /// Use absolute pixel coordinates for a subwindow. Callers must associate
    /// the frame with this calibration. Concurrent reads use disjoint outputs.
    void unproject(const Depth &input, mask::Window region, DepthPoints out,
                   const std::stop_token &stop = {}) const;

private:
    geo::Extent2 size_;
    std::vector<geo::Point2> rays_;
};

/// Signed meter residuals on corresponding samples. Either missing input
/// yields no result. Callers establish common camera and pixel coordinates.
void depth_error(std::span<const Reading> actual, std::span<const Reading> expected,
                 std::span<std::optional<double>> out);

/// Retain the winning source pixel and its target-camera axial depth in meters.
struct Registered {
    double z_m;
    std::size_t source_pixel;
    std::optional<float> confidence;
};

/// Account for coverage and occlusion during depth registration.
struct Registration {
    std::size_t missing = 0, behind = 0, outside = 0, occluded = 0, visible = 0;
};

/// Reproject a full depth frame onto a target camera using nearest pixel
/// centers and a z-buffer in target meters. Ties keep the earlier row.
/// Source indices refer to input.source, with X fastest. Empty cells
/// are unknown. Both coordinate frames must be right-handed and metric.
Registration register_depth(const Depth &input, const Optics &from, const geo::Pose &to_target,
                            const Optics &to, std::span<std::optional<Registered>> output,
                            const std::stop_token &stop = {});

} // namespace didpix::scene
