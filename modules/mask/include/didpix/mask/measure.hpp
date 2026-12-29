#pragma once

/// @file
/// @brief Foreground counts, tight bounds and first moments in grid coordinates.

#include <didpix/mask/tiles.hpp>
#include <optional>

namespace didpix::mask {

/// Cell centers in grid edge coordinates. No physical spacing or world units.
struct Center {
    double x, y, z;
    bool operator==(const Center &) const = default;
};

/// Empty foreground has a count of zero and no spatial estimates.
struct Metrics {
    std::uint64_t count = 0;
    std::optional<Window> bounds;
    std::optional<Center> centroid;
    bool operator==(const Metrics &) const = default;
};

/// Incremental measurements for disjoint foreground spans in any order.
/// The caller guarantees disjointness. Empty aggregates have no bounds or center.
class Moments {
public:
    /// Accumulate the contribution of a complete interval without expanding it.
    void add(Run r);

    /// Read the aggregate without consuming the accumulator.
    [[nodiscard]] Metrics result() const;

private:
    std::uint64_t count_ = 0;
    Window box_{};
    long double x_ = 0, y_ = 0, z_ = 0;
};

/// Count only occupied cells. The count fits whenever the grid is valid.
[[nodiscard]] std::uint64_t count(const Dense &input, const std::stop_token &stop = {});

/// Count occupied cells directly from the canonical run lengths.
[[nodiscard]] std::uint64_t count(const Runs &input, const std::stop_token &stop = {});

/// Count occupied cells across populated tiles without expanding the full grid.
[[nodiscard]] std::uint64_t count(const Tiles &input, const std::stop_token &stop = {});

/// Combined count, minimal half-open bounds and centroid in a single traversal.
/// Window results retain absolute coordinates in the original mask.
[[nodiscard]] Metrics measure(const Dense &input, const std::stop_token &stop = {});

/// Accumulate occupancy, bounds and center from foreground intervals.
[[nodiscard]] Metrics measure(const Runs &input, const std::stop_token &stop = {});

/// Combine occupied tile contributions in global coordinates.
[[nodiscard]] Metrics measure(const Tiles &input, const std::stop_token &stop = {});

/// Restrict the dense scan to the requested half-open window.
[[nodiscard]] Metrics measure(const Dense &input, Window w, const std::stop_token &stop = {});

/// Measure the intersections of the runs with the requested window.
[[nodiscard]] Metrics measure(const Runs &input, Window w, const std::stop_token &stop = {});

/// Restrict tile contributions to the requested global window.
[[nodiscard]] Metrics measure(const Tiles &input, Window w, const std::stop_token &stop = {});

} // namespace didpix::mask
