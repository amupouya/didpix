#pragma once

/// @file
/// @brief Pin a suggested record to exact prediction evidence without publishing a human edit.

#include <didpix/predict/proposal.hpp>
#include <didpix/predict/spatial.hpp>
#include <didpix/ann/edit.hpp>

namespace didpix::predict {

/// Preserve joint confidence independently of the shape stored in a human annotation.
/// A missing point requires separate visibility evidence and cannot be silently materialized.
struct PoseEvidence {
    ann::ShapeId shape;
    std::variant<std::vector<Landmark<geo::Point2>>, std::vector<Landmark<geo::Point3>>> points;
};

/// The object key reserves the proposed result identity. It is independent of the delivery ID.
/// All attachments in one observation share a single source. Track observations retain their own.
struct Observation {
    uint64_t proposal, payload;
    ann::ObjectKey object;
    ann::Subject subject;
    std::vector<Score> scores;
    ann::ShapeSource source;
    std::vector<ann::Attachment> shapes = {};
    std::shared_ptr<const ann::Track> track = {};
    std::optional<PoseEvidence> pose = {};
};

/// Keep exact model evidence available across a correction, rejection, undo and redo.
/// The record stays inferred and cannot be inserted into a human document unchanged.
class Payload {
public:
    /// Build a typed suggestion once at the producer boundary. The first score is the
    /// proposal confidence. All scores, including secondary classifications, are retained.
    Payload(const ann::Context &request, const ann::Context &current, const Classes &classes,
            Observation observation, size_t max_bytes = 1u << 26, std::stop_token stop = {});

    /// Resolve a v1 region handoff. Require an exact source, identity and payload match.
    Payload(const Suggestion &item, const ann::Context &current, FrameRef frame, uint64_t payload,
            ann::ObjectKey object, ann::ShapeId shape, const ann::ShapeSource &source,
            std::stop_token stop = {});

    [[nodiscard]] std::shared_ptr<const ann::Proposal> proposal() const noexcept {
        return proposal_;
    }

    [[nodiscard]] const ann::Record &record() const & noexcept { return *record_; }

    const ann::Record &record() const && = delete;

    [[nodiscard]] std::span<const Score> scores() const & noexcept { return scores_; }

    std::span<const Score> scores() const && = delete;

    [[nodiscard]] const PoseEvidence *pose() const & noexcept { return pose_ ? &*pose_ : nullptr; }

    const PoseEvidence *pose() const && = delete;

private:
    std::vector<Score> scores_;
    std::optional<PoseEvidence> pose_;
    std::shared_ptr<const ann::Proposal> proposal_;
    std::shared_ptr<const ann::Record> record_;
};

} // namespace didpix::predict
