#pragma once

/// @file
/// @brief Pixel-center sampling of bounded regions on individual grid slices.

#include <didpix/geo/polys.hpp>
#include <didpix/mask/runs.hpp>

namespace didpix::raster {

/// Immutable scanline index for a validated planar region in grid coordinates.
/// Copies edges, retaining no caller storage. Count input vertices including
/// repeated closures against max_vertices. Invalid topology is never repaired.
///
/// Sample (x + .5, y + .5). Nonhorizontal edges are active on [low Y, high Y).
/// Sorted crossings define [left, right) spans, independent of ring direction.
/// Holes and disjoint shells must satisfy the geo::PolyView contract.
class Fill {
public:
    /// Validate the region and prepare reusable edge ranges for subsequent queries.
    Fill(geo::PolyView region, mask::Shape grid, std::size_t max_vertices,
         const std::stop_token &stop = {});

    /// Restrict to a half-open grid window on one Z slice. The returned shape
    /// and coordinates stay global, with background outside the window.
    /// Empty windows produce no runs. Reversed or out-of-grid windows fail.
    [[nodiscard]] mask::Runs runs(mask::Window window, std::size_t max_runs,
                                  const std::stop_token &stop = {}) const;

    /// Independent, ordered snapshots, including repeated or overlapping windows.
    /// max_runs covers the sum of all outputs. Budget exhaustion throws
    /// length_error. Cancellation throws runtime_error with no partial result.
    [[nodiscard]] std::vector<mask::Runs> windows(std::span<const mask::Window> queries,
                                                  std::size_t max_runs,
                                                  const std::stop_token &stop = {}) const;

private:
    struct Edge {
        geo::Point2 a, b;
        std::uint32_t first, end, subtree_end;
    };

    mask::Shape grid_;
    std::vector<Edge> edges_;
    std::uint32_t left_, right_ = 0;
};

} // namespace didpix::raster
