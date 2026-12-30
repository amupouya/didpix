#pragma once

/// @file
/// @brief Follow actual image placements without restoring previously clipped labels.

#include <didpix/apps/playground/run.hpp>
#include <didpix/pipe/labels.hpp>

namespace didpix::apps::playground {

struct LabelChange {
    data::Id stage;
    size_t input;
    bool lost;
    std::optional<double> visibility;
    std::vector<ann::LandmarkId> outside;
};

struct Labels {
    /// One final row per original attachment. Disconnected line parts remain
    /// separate. Evidence visibility on the final row is local to its last warp.
    std::vector<pipe::Derived> rows;
    std::vector<LabelChange> changes;
};

/// The host supplies labels for the exact image sample and revision. Track
/// anchors remain immutable. Supply a skeleton for horizontal mirror pairs.
[[nodiscard]] Labels labels(const Result &result, std::span<const pipe::Label> input,
                            const ann::Skeleton *skeleton = nullptr, pipe::LabelLimits limits = {},
                            size_t max_changes = 1u << 20);

} // namespace didpix::apps::playground
