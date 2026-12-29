#pragma once

/// @file
/// @brief Independent authored and projected visibility for each sensor observation.

#include <didpix/ann/object.hpp>
#include <didpix/scene/sensor.hpp>
#include <didpix/scene/calib.hpp>

namespace didpix::ann {

/// Missing sensor evidence alone cannot establish that an object was lost.
enum class Visibility : std::uint8_t { unknown, visible, occluded, truncated, outside, lost };

struct ViewKey {
    ObjectKey object;
    scene::Id scene, sensor, segment;
    scene::Time time;
    std::optional<std::uint64_t> landmark = {};
    auto operator<=>(const ViewKey &) const = default;
};

/// Human-authored visibility with its author and independent revision.
struct Override {
    Visibility state;
    std::uint64_t author, revision;
};

/// Retain the calibration identity that produced a geometric sighting.
struct Evidence {
    scene::Sight sight;
    scene::Id calibration;
};

/// A missing sample represents a gap, never an object deletion. The
/// authored state remains accessible during gaps and projection refreshes.
struct Observation {
    ViewKey key;
    std::optional<scene::Id> sample;
    std::optional<Override> authored = {};
    std::optional<Evidence> projection = {};
};

/// Identify which evidence supplied the resolved display state.
enum class VisibilitySource : std::uint8_t { none, human, projection };

/// Keep observation gaps separate from obsolete calibration evidence.
struct Display {
    Visibility state;
    VisibilitySource source;
    bool missing, stale;
};

/// A geometric projection only supplies a display hint. No current
/// calibration means projection evidence cannot be treated as current.
[[nodiscard]] Display resolve(const Observation &view, std::optional<scene::Id> calibration);

/// Immutable, sorted per-view observations with exact lookup and
/// independently replaceable projection evidence.
class Views {
public:
    /// Validate and order observations for exact per-view lookup.
    explicit Views(std::vector<Observation> rows);

    [[nodiscard]] std::span<const Observation> rows() const & noexcept { return rows_; }

    std::span<const Observation> rows() const && = delete;

    /// Return a borrowed observation, or null when no exact key is present.
    [[nodiscard]] const Observation *find(const ViewKey &key) const & noexcept;
    const Observation *find(const ViewKey &) const && = delete;

    /// Replace sensor and projection evidence while preserving any human override.
    [[nodiscard]] Observation refresh(const ViewKey &key, std::optional<scene::Id> sample,
                                      std::optional<Evidence> evidence) const;

private:
    std::vector<Observation> rows_;
};

} // namespace didpix::ann
