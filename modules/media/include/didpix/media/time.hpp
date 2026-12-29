#pragma once

/// @file
/// @brief Presentation-time and keyframe indexing for one stream segment.

#include <didpix/media/probe.hpp>
#include <didpix/scene/clock.hpp>
#include <optional>

namespace didpix::media {

/// Keep the original timestamps in stream ticks. Missing timestamps are
/// addressable by ordinal only. They are never synthesized from a frame rate.
struct Stamp {
    std::optional<std::int64_t> pts;
    std::optional<std::int64_t> duration = {};
    bool key = false;
};
enum class Seek { exact, previous, next, nearest };

struct SeekPoint {
    std::size_t ordinal;
    std::optional<std::size_t> anchor;
    scene::Time time;
};

/// Input order is presentation order. Ties resolve to the earlier timestamp
/// and then first ordinal. A new discontinuity needs a new timeline.
class Timeline {
public:
    Timeline(scene::Clock clock, std::span<const Stamp> frames, const Limits &limits = {});

    [[nodiscard]] scene::Clock clock() const noexcept { return clock_; }

    [[nodiscard]] std::span<const Stamp> frames() const & noexcept { return stamps_; }

    std::span<const Stamp> frames() const && = delete;

    /// Search in nanoseconds within an inclusive tolerance. The anchor is the
    /// most recent timestamped keyframe no later than the selected ordinal.
    [[nodiscard]] std::optional<SeekPoint> seek(scene::Time target, Seek mode = Seek::nearest,
                                                std::uint64_t tolerance = UINT64_MAX) const;

    /// Half-open presentation interval. Results borrow this index.
    [[nodiscard]] std::span<const SeekPoint> window(scene::Time begin, scene::Time end) const &;
    std::span<const SeekPoint> window(scene::Time, scene::Time) const && = delete;

private:
    scene::Clock clock_;
    std::vector<Stamp> stamps_;
    std::vector<SeekPoint> index_;
};

} // namespace didpix::media
