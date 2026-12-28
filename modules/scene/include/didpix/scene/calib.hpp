#pragma once

#include <didpix/scene/sensor.hpp>
#include <didpix/geo/camera.hpp>

namespace didpix::scene {

/// Integer coordinates denote pixel centers. Dimensions are nonzero.
struct Optics {
    geo::Camera camera;
    geo::Extent2 size;
    [[nodiscard]] Optics transformed(const geo::Map2 &centers, geo::Extent2 output) const;
};

struct Calibration {
    Id version, segment;
    Time begin, end;
    geo::Pose to_rig;
    std::optional<Optics> optics = {};
};

/// Disjoint half-open validity intervals per segment. Camera and depth
/// frames with optics are right-handed and metric. Lookup never selects
/// the latest calibration as a fallback for a gap or stale version.
class History {
public:
    History(Sensor sensor, std::vector<Calibration> versions);
    [[nodiscard]] Sensor sensor() const noexcept { return sensor_; }
    [[nodiscard]] const Calibration *at(Id segment, Time time,
                                        std::optional<Id> version = {}) const &;
    const Calibration *at(Id, Time, std::optional<Id> = {}) const && = delete;

private:
    Sensor sensor_;
    std::vector<Calibration> versions_;
};

struct Key {
    Id segment;
    Time time;
    geo::Pose rig_to_world;
};

/// Exact keys stay fixed. No extrapolation, interpolation across cuts or
/// interpolation across adjacent keys farther apart than the given limit.
class Trajectory {
public:
    Trajectory(Id scene, std::vector<Key> keys);
    [[nodiscard]] Id scene() const noexcept { return scene_; }
    [[nodiscard]] std::optional<geo::Pose> at(Id segment, Time time,
                                              std::uint64_t max_gap_ns) const;

private:
    Id scene_;
    std::vector<Key> keys_;
};

struct Alignment {
    geo::Pose pose;
    Id from_version, to_version;
};

/// Without a trajectory assume a stationary rig. With one, resolve the
/// two capture times independently before composing through world space.
[[nodiscard]] std::optional<Alignment> align(const History &from, Sample a, const History &to,
                                             Sample b, const Trajectory *motion = nullptr,
                                             std::uint64_t max_gap_ns = 0);

enum class Sight : std::uint8_t { visible, missing, nonfinite, behind, horizon, outside };

struct Projection {
    Sight status;
    std::optional<geo::Point2> pixel;
};

/// One result per input. Outside pixels remain available for clipping.
void project(const Optics &optics, const geo::Pose &to_camera, std::span<const geo::Point3> points,
             std::span<Projection> output, geo::Presence present = {});

} // namespace didpix::scene
