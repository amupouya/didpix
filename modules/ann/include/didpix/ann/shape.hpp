#pragma once

/// @file
/// @brief Spatial attachments, original element identities and bounded planar hit testing.

#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/obb.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/mask/runs.hpp>
#include <didpix/scene/attr.hpp>
#include <didpix/scene/sensor.hpp>
#include <variant>

namespace didpix::ann {

/// A shape has an identity independent of its owning object and geometry version.
using ShapeId = std::uint64_t;

/// Select the coordinate convention in which the geometry is interpreted.
enum class SpaceKind : std::uint8_t { edges, centers, physical };

/// Resource version and calibration version evolve independently.
struct Space {
    std::uint64_t resource;
    SpaceKind kind = SpaceKind::edges;
    std::optional<scene::Source> view = {};
    std::optional<std::uint64_t> calibration = {};
    std::optional<geo::Frame> frame = {};
    bool operator==(const Space &) const = default;
};

/// Associate a landmark ID with a position in the declared space.
template <class P>
struct Joint {
    LandmarkId id;
    P point;
};

using Joints2 = std::vector<Joint<geo::Point2>>;
using Joints3 = std::vector<Joint<geo::Point3>>;

/// Preserve vertex order for an open planar path.
using Line = std::vector<geo::Point2>;

/// Instance regions may overlap. Panoptic regions require disjoint occupancy.
enum class MaskKind : std::uint8_t { semantic, instance, panoptic, depth, volume };

/// A mask and the segmentation semantics used to interpret it.
struct Region {
    mask::Runs cells;
    MaskKind kind = MaskKind::instance;
    std::optional<std::uint64_t> segment = {};
};

/// Kind of original spatial element referenced by the selection.
enum class Element : std::uint8_t { point, vertex, face };

/// Preserve the original element IDs, never preview row numbers.
struct Selection {
    Element kind;
    std::vector<std::uint64_t> ids;
};

/// Preserve the native shape representation through editing and review.
using Geometry = std::variant<geo::XYXY, geo::OBB, geo::Polys, Line, Joints2, Joints3, geo::Cuboid,
                              geo::Pose, Region, Selection>;

/// Bind a versioned shape to an exact object and source space.
struct Attachment {
    ShapeId id;
    ObjectKey object;
    std::uint64_t version;
    Space space;
    Geometry geometry;
};

/// A source has either a contiguous element domain [0,count) or a
/// sorted, unique list of original IDs. Prepare once for repeated lookups.
class Elements {
public:
    /// Describe contiguous source element IDs in the half-open interval [0, count).
    Elements(scene::Source source, Element kind, std::uint64_t count);

    /// Own a sparse set of original element IDs for repeated membership checks.
    Elements(scene::Source source, Element kind, std::vector<std::uint64_t> ids);

    /// Check both the source reference and element kind.
    [[nodiscard]] bool contains(scene::Ref ref, Element kind) const;

private:
    scene::Source source_;
    Element kind_;
    std::uint64_t count_;
    std::vector<std::uint64_t> ids_;
};

/// Check the declared source, skeleton and optional image bounds. Returns
/// false for out-of-frame geometry without clipping it. Malformed input throws.
struct ShapeSource {
    Space space;
    std::optional<mask::Shape> extent = {};
    const Skeleton *skeleton = nullptr;
    const Elements *elements = nullptr;
};

/// Report out-of-frame geometry separately from structurally invalid input.
[[nodiscard]] bool validate(const Attachment &item, const ShapeSource &source);

/// One source and layer per call. Enforce unique attachment and panoptic
/// segment IDs and disjoint panoptic cells, while allowing instance overlap.
void validate_layer(std::span<const Attachment> items, std::size_t max_runs,
                    const std::stop_token &stop = {});

/// Missing output correspondences are explicit. Both lists are sorted and unique.
[[nodiscard]] std::vector<std::uint64_t> lost(std::span<const std::uint64_t> selected,
                                              std::span<const std::uint64_t> preserved,
                                              std::size_t limit);

/// Continuous planar extent. Lines and joints may have zero width or height.
/// A spatial payload has no implicit planar projection.
[[nodiscard]] std::optional<geo::XYXY> bounds(const Geometry &geometry);

/// Index one planar space. Borrow immutable attachments for its lifetime.
/// Return input indices in source order. Tolerance applies to paths and points.
class ShapeIndex {
public:
    /// The input array and its geometries must outlive the index.
    explicit ShapeIndex(std::span<const Attachment> items);
    ShapeIndex(std::vector<Attachment> &&) = delete;

    /// Return matching input positions subject to separate candidate and result limits.
    [[nodiscard]] std::vector<std::size_t> hit(geo::Point2 point, double tolerance,
                                               std::size_t max_candidates, std::size_t max_hits,
                                               const std::stop_token &stop = {}) const;

private:
    struct Entry {
        geo::XYXY box;
        std::size_t row;
        double right;
    };

    std::span<const Attachment> items_;
    std::vector<Entry> index_;
};

} // namespace didpix::ann
