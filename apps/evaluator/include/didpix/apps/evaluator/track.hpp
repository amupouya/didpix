#pragma once

/// @file
/// @brief Reconstruct chronological tracking evidence from score-ordered detections.

#include <didpix/apps/evaluator/detect.hpp>
#include <didpix/eval/track.hpp>

namespace didpix::apps::evaluator {

/// Supply every sample once, in chronological order within each segment.
/// A cut resets associations and is mandatory across scenes and sources.
/// An absent view may contain no recorded objects.
struct Instant {
    data::Ref sample;
    scene::Time time;
    bool cut = false, missing = false;
};

struct Tracking {
    eval::Tracking score;
    size_t missing;
    std::vector<data::Ref> switch_samples;
};

/// Detection object IDs must be persistent track identities on each side.
/// Retain missing frames in the timeline without creating false negatives.
[[nodiscard]] Tracking track(const Detection &run, std::span<const Instant> timeline,
                             std::uint64_t max_gap_ns = UINT64_MAX, data::Limits limits = {});

} // namespace didpix::apps::evaluator
