#pragma once

/// @file
/// @brief Sequence-level tracking evidence from ordered frame matches.

#include <didpix/eval/match.hpp>
#include <didpix/scene/clock.hpp>

namespace didpix::eval {
/// Object IDs in each event are persistent track IDs. Each frame has one
/// sample ID. Cuts start new segments and reset identity correspondence.
struct Frame {
    Id sample;
    scene::Time time;
    bool cut;
    std::span<const Event> events;
};

struct Switch {
    Id sample, reference, previous, current;
};

struct Tracking {
    Counts counts;
    size_t frames, fragments;
    Metric mota, mean_similarity;
    std::vector<Switch> switches;
};

/// One sequence, chronological within segments. Compare with the last
/// matched identity within max_gap_ns. A fragment requires an observed
/// unmatched reference between two hits. Missing views have no events.
[[nodiscard]] Tracking track(std::span<const Frame> frames, uint64_t max_gap_ns = UINT64_MAX,
                             std::stop_token stop = {});
} // namespace didpix::eval
