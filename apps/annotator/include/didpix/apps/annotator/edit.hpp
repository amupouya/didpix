#pragma once

/// @file
/// @brief Build revision-checked changes and preview compound gestures across samples.

#include <didpix/apps/annotator/tiles.hpp>

namespace didpix::apps::annotator {

/// One selection in the pinned document. Include the revision to prevent
/// accidental edits after a refresh. Evidence follows protected scope order.
struct Target {
    ann::SampleId sample;
    ann::ObjectKey object;
    std::vector<ann::Intersection> overlaps = {};
    std::optional<ann::Decision> policy = {};
};

/// An explicit replacement assigns the full label set, including attributes.
/// Deletion is a separate command. Both produce one reversible document batch.
[[nodiscard]] ann::Batch relabel(const ann::Document &doc, std::uint64_t head,
                                 std::span<const Target> targets,
                                 std::span<const ann::Label> labels, std::size_t limit,
                                 std::stop_token stop = {});
[[nodiscard]] ann::Batch remove(const ann::Document &doc, std::uint64_t head,
                                std::span<const Target> targets, std::size_t limit,
                                std::stop_token stop = {});

/// Clone object labels and static geometry with fresh IDs. Supply one source
/// per shape. Relationships, tracks and review history stay with the original.
struct CopyShape {
    ann::ShapeId id;
    ann::ShapeSource source;
};

[[nodiscard]] ann::Change duplicate(const ann::Document &doc, const Target &target,
                                    ann::ObjectId id, std::span<const CopyShape> shapes);
/// Replace or add a planar or spatial attachment. Validate its exact source
/// and advance both object and shape revision before preparing the change.
[[nodiscard]] ann::Change attach(const ann::Document &doc, const Target &target, ann::ShapeId id,
                                 ann::Geometry geometry, const ann::ShapeSource &source);

struct Paint {
    ann::ObjectId owner;
    std::vector<mask::Cell> path;
    Brush brush;
    mask::Ink action;
    mask::TileBudget budget;
};

/// Host-serializable intent. Keep the inputs pinned for replay. A gesture
/// may combine one tiled stroke with related object mutations.
struct Gesture {
    ann::Batch batch;
    std::optional<Paint> ink = {};
};

[[nodiscard]] std::shared_ptr<const ann::Edit> preview(const ann::Document &doc, Gesture gesture,
                                                       std::stop_token stop = {});

} // namespace didpix::apps::annotator
