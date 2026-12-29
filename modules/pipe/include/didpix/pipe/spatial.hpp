#pragma once

/// @file
/// @brief Resolved sensor, point, mesh and volume stages with source correspondence.

#include <didpix/pipe/map.hpp>
#include <didpix/scene/calib.hpp>
#include <didpix/scene/cloud.hpp>
#include <didpix/scene/depth.hpp>
#include <didpix/scene/mesh.hpp>
#include <didpix/scene/sync.hpp>
#include <didpix/scene/volume.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/grid.hpp>

namespace didpix::pipe {

/// Reframing moves both measurements and the sensor basis. Perturbation
/// moves objects in a fixed physical frame and leaves sensors in place.
enum class Motion { reframe, perturb };

struct Spatial {
    Motion mode;
    PoseStep step;
};

/// Change coordinates in bounded blocks, retaining the caller's point order.
void move_points(const Spatial &motion, std::span<const geo::Point3> input,
                 std::span<geo::Point3> output, std::stop_token stop = {});

/// Apply exactly the same physical transform to linked annotation cuboids.
void move_boxes(const Spatial &motion, std::span<const geo::Cuboid> input,
                std::span<geo::Cuboid> output, std::stop_token stop = {});

/// Resolve the new world-to-camera transform. The supplied calibration is immutable.
[[nodiscard]] geo::Pose camera_pose(const Spatial &motion, const geo::Pose &original);

/// Convert pixel edges to the camera's center convention before updating intrinsics.
[[nodiscard]] scene::Optics camera_image(const scene::Optics &camera, const Placement &placement);

enum class Availability { observed, missing, dropped };

struct Observation {
    scene::Match match;
    Availability state;
};

/// Query-major output. Explicit sensor dropout retains the matched source ID and time.
[[nodiscard]] std::vector<Observation>
synchronize(const scene::Rig &rig, std::span<const scene::Query> queries,
            std::span<const scene::Id> dropped, std::size_t max_slots, std::stop_token stop = {});

/// Borrow sensor history only during registration. A stale version produces a gap.
struct SensorSample {
    const scene::History &history;
    scene::Sample sample;
};

struct CameraLink {
    scene::Source source, target;
    scene::Alignment alignment;
    scene::Optics camera;
};

/// Resolve both calibration versions and optional ego-motion at the selected timestamps.
[[nodiscard]] std::optional<CameraLink> camera_link(SensorSample source, SensorSample target,
                                                    const scene::Trajectory *trajectory = nullptr,
                                                    std::uint64_t max_gap_ns = 0);

/// Preserve missing, outside, behind and horizon statuses for every point.
void project(const CameraLink &link, std::span<const geo::Point3> points,
             std::span<scene::Projection> output, geo::Presence valid = {},
             std::stop_token stop = {});

/// Align depth into the linked target. Unobserved target pixels remain empty.
[[nodiscard]] scene::Registration align_depth(const CameraLink &link, const scene::Depth &depth,
                                              const scene::Optics &source,
                                              std::span<std::optional<scene::Registered>> output,
                                              std::stop_token stop = {});

struct Cloud {
    scene::Counts counts;
    std::vector<scene::Point> points;
    std::vector<scene::Ref> dropped;
};

/// Use each sweep's resolved selection. Each retained point and deliberate
/// dropout keeps its original sensor, observation and sparse element ID.
[[nodiscard]] Cloud cloud(std::span<const scene::Sweep> sweeps, const geo::Grid3 *region,
                          std::size_t max_points, std::stop_token stop = {});

struct Representatives {
    scene::Counts counts;
    std::vector<scene::Point> points;
    std::vector<scene::Ref> contributors;
    std::vector<std::size_t> offsets;
};

/// Keep one deterministic source point per populated cell. Contributors
/// for row i occupy the half-open interval offsets[i] to offsets[i+1].
[[nodiscard]] Representatives thin(std::span<const scene::Sweep> sweeps, geo::Grid3 grid,
                                   std::size_t max_points, std::stop_token stop = {});

struct Triangle {
    scene::Ref face;
    std::array<scene::Ref, 3> vertices;
    std::array<geo::Point3, 3> positions;
};

/// Transform selected faces and retain the ordered source corners, including shared vertices.
[[nodiscard]] std::vector<Triangle> faces(const Spatial &motion, const scene::Surface &surface,
                                          std::span<const std::size_t> selected,
                                          std::size_t max_faces, std::stop_token stop = {});

struct Voxel {
    scene::Ref cell;
    geo::Point3 center;
    scene::State state;
};

/// Enumerate a half-open XYZ window in X-fastest order. Unknown space stays unknown.
[[nodiscard]] std::vector<Voxel> voxels(const Spatial &motion, const scene::Volume &volume,
                                        geo::Cell begin, geo::Cell end, std::size_t max_cells,
                                        std::stop_token stop = {});

} // namespace didpix::pipe
