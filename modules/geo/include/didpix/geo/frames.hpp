#pragma once

/// @file
/// @brief Rotations and transformations between physical coordinate frames.

#include <cstdint>
#include <didpix/geo/coords.hpp>
#include <array>

namespace didpix::geo {

/// A right-handed active rotation. Quaternions use scalar-first order.
class Rotation {
public:
    /// Start with the identity orientation.
    Rotation() = default;

    /// Construct a rotation from scalar-first quaternion components.
    Rotation(double w, double x, double y, double z);

    [[nodiscard]] std::array<double, 4> quaternion() const noexcept { return q_; }

    /// Rotate a direction without applying a translation.
    [[nodiscard]] Vec3 apply(Vec3 v) const;

    [[nodiscard]] Vec3 x_axis() const { return apply({1, 0, 0}); }

    [[nodiscard]] Vec3 y_axis() const { return apply({0, 1, 0}); }

    [[nodiscard]] Vec3 z_axis() const { return apply({0, 0, 1}); }

private:
    std::array<double, 4> q_{1, 0, 0, 0};
};

/// Rotate by the signed angle in radians about the supplied axis.
[[nodiscard]] Rotation axis_angle(Vec3 axis, double radians);

/// Require an orthonormal right-handed basis, given as column vectors.
[[nodiscard]] Rotation basis(Vec3 x, Vec3 y, Vec3 z);

/// Reverse the rotation by exchanging its source and destination bases.
[[nodiscard]] Rotation inverse(Rotation r);

/// Apply the first rotation followed by the second.
[[nodiscard]] Rotation then(Rotation first, Rotation second);

/// Shortest arc. Fractions outside [0,1] are rejected.
[[nodiscard]] Rotation slerp(Rotation a, Rotation b, double fraction);

/// Choose which convention describes the local Z axis.
enum class Hand : std::uint8_t { right, left };

/// User-defined identity. Left-handed coordinates negate local Z to enter
/// the right-handed metric convention used for rotations and translations.
struct Frame {
    std::uint64_t id;
    double meters_per_unit = 1;
    Hand hand = Hand::right;
    bool operator==(const Frame &) const = default;
};

/// Rotation and translation in canonical target axes. Translation is in meters.
/// Physical measurements are converted only at the two endpoints of a chain.
class Pose {
public:
    Pose(Frame source, Frame target, Rotation rotation = {}, Vec3 translation_m = {});

    [[nodiscard]] Frame source() const noexcept { return from_; }

    [[nodiscard]] Frame target() const noexcept { return to_; }

    [[nodiscard]] Rotation rotation() const noexcept { return r_; }

    [[nodiscard]] Vec3 translation() const noexcept { return t_; }

    /// Map a source position to target coordinates, including the translation.
    [[nodiscard]] Point3 apply(Point3 point) const;

    /// Displacements include unit conversion but no translation.
    [[nodiscard]] Vec3 displacement(Vec3 vector) const;

    /// Apply the same frame conversion to every point in input order.
    void apply(std::span<const Point3> input, std::span<Point3> output) const;

private:
    Frame from_, to_;
    Rotation r_;
    Vec3 t_;
};

/// Exchange the source and target frames and undo the rigid motion.
[[nodiscard]] Pose inverse(const Pose &pose);

/// Fails if the intermediate frame descriptors differ.
[[nodiscard]] Pose then(const Pose &first, const Pose &second);

/// Linear translation and shortest-arc rotation at t in the closed interval [t0,t1].
[[nodiscard]] Pose interpolate(const Pose &a, const Pose &b, double t0, double t1, double t);

} // namespace didpix::geo
