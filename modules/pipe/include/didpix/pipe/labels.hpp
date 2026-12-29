#pragma once

/// @file
/// @brief Derived label geometry and independent evaluation of visibility rules.

#include <didpix/pipe/map.hpp>
#include <didpix/ann/policy.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/ann/track.hpp>

namespace didpix::pipe {

struct Anchor {
    ann::TrackId track;
    ann::Instant at;
    bool locked;
    bool operator==(const Anchor &) const = default;
};

/// A label borrows its source attachment only during measurement.
struct Label {
    Origin origin;
    const ann::Attachment &shape;
    ann::ClassId category;
    std::optional<Anchor> anchor = {};
};

/// Enough identity to locate the authored geometry even after complete clipping.
struct Witness {
    Origin origin;
    ann::ObjectKey object;
    ann::ShapeId shape;
    std::uint64_t revision;
    ann::ClassId category;
    std::optional<Anchor> anchor;
};

struct LabelEvidence {
    Witness witness;
    std::optional<double> visibility = {};
    std::optional<double> size = {};
};

/// Geometry uses destination edge coordinates. The first surviving line
/// fragment is in geometry. Any further disconnected paths stay separate.
struct Derived {
    LabelEvidence evidence;
    std::optional<ann::Geometry> geometry = {};
    std::vector<ann::Line> fragments = {};
    std::vector<ann::LandmarkId> outside = {};
};

struct LabelLimits {
    std::size_t shapes = 1u << 20;
    std::size_t vertices = 1u << 24;
    std::uint32_t runs = 1u << 22;
    std::stop_token stop = {};
};

/// Apply one resolved image stage. Retain fully clipped rows and unknown
/// measurements. A mirror swaps only the pairs declared by the skeleton.
[[nodiscard]] std::vector<Derived> labels(std::span<const Label> input, const Placement &placement,
                                          const ann::Skeleton *mirror = nullptr,
                                          LabelLimits limits = {});

/// Remap a planar region with its segment identity. Integral crops operate
/// directly on runs. Other maps sample pixel centers after mapping the contours.
[[nodiscard]] Derived label_mask(const Label &label, const Placement &placement,
                                 LabelLimits limits = {});

/// Transform a physical attachment without modifying its source pose or keyframe.
[[nodiscard]] Derived label_pose(const Label &label, const geo::Pose &pose,
                                 LabelLimits limits = {});

/// Resolve sparse point, face or vertex membership against a sorted list
/// of retained source IDs. The caller supplies IDs from the same source.
[[nodiscard]] Derived label_selection(const Label &label, Origin origin,
                                      std::span<const std::uint64_t> retained,
                                      LabelLimits limits = {});

struct Verdict {
    Witness witness;
    std::uint64_t policy;
    ann::Decision decision;
};

/// Evaluate retained observations against a compatible policy. Decisions
/// describe derived outputs and never edit locked anchors or the source.
[[nodiscard]] std::vector<Verdict> evaluate(std::span<const Derived> rows,
                                            ann::SchemaVersion schema, const ann::Policy &policy,
                                            LabelLimits limits = {});

} // namespace didpix::pipe
