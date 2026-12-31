#pragma once
/// @file
/// @brief Bounded extensions from a supplied association, never proximity alone.
#include <didpix/apps/autolabel/evidence.hpp>
#include <didpix/ann/track.hpp>

namespace didpix::apps::autolabel {
enum class Barrier { none, gap, cut, ambiguous, protected_key, out_of_order, lost, limit };

struct Association {
    uint64_t frame;
    std::optional<ann::TrackId> track;
    ann::Keyframe key;
    bool gap = false;
};

struct Extension {
    size_t accepted;
    Barrier barrier;
    /// Null when the first observation was unusable. The old track is never mutated.
    std::shared_ptr<const ann::Track> proposal;
};

struct Interval {
    ann::Instant anchor;
    uint64_t frame, max_gap_ns, max_span_ns;
    bool reverse = false;
};

/// Stop at the first discontinuity. The caller retains the unprocessed suffix.
[[nodiscard]] Extension extend(const Ticket &, const ann::Track &, Interval,
                               std::span<const Association>, std::stop_token stop = {});
} // namespace didpix::apps::autolabel
