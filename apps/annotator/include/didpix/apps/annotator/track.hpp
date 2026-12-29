#pragma once

/// @file
/// @brief Pin video frame ordinals and PTS for manual and propagated track edits.

#include <didpix/ann/track.hpp>
#include <didpix/media/time.hpp>

namespace didpix::apps::annotator {

/// One pinned stream segment. Missing PTS remains navigable by ordinal only.
struct Frame {
    scene::Id segment;
    std::size_t ordinal;
    std::optional<std::int64_t> pts;
    std::optional<scene::Time> time;
    bool operator==(const Frame &) const = default;
};

[[nodiscard]] Frame frame(const media::Timeline &video, scene::Id segment, std::size_t ordinal);

struct Timeline {
    Timeline(const media::Timeline &source, scene::Id id) : video(source), segment(id) {}

    Timeline(media::Timeline &&, scene::Id) = delete;

    const media::Timeline &video;
    scene::Id segment;
    /// Reject stale timestamps and cuts. Equal presentation times share one
    /// track instant even when distinct frame ordinals are visible in the UI.
    [[nodiscard]] ann::Instant resolve(Frame pin) const;
    [[nodiscard]] ann::TrackSample sample(const ann::Track &track, Frame pin,
                                          std::uint64_t gap_ns) const;
    [[nodiscard]] ann::Track correct(const ann::Track &track, Frame pin,
                                     std::shared_ptr<const ann::Attachment> shape,
                                     ann::Visibility visibility = ann::Visibility::visible,
                                     bool lock = false) const;
    [[nodiscard]] std::pair<ann::Track, ann::Track>
    split(const ann::Track &track, Frame at, ann::TrackId left, ann::TrackId right) const;
};

struct Candidate {
    Frame pin;
    std::shared_ptr<const ann::Attachment> shape;
    ann::Visibility visibility = ann::Visibility::visible;
};

/// Preview both sides of the anchor against manual keys, cuts and locks.
/// Split results retain their parents. Rejoin using ann::Track::merge
/// with an explicit collision policy.
[[nodiscard]] ann::Track propagate(const Timeline &timeline, const ann::Track &track, Frame anchor,
                                   std::span<const Candidate> input, std::uint64_t gap_ns,
                                   media::Limits limits = {});

} // namespace didpix::apps::annotator
