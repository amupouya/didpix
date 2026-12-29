#pragma once

/// @file
/// @brief Extraction of polygon boundaries and holes from binary masks.

#include <didpix/geo/polys.hpp>
#include <didpix/mask/tiles.hpp>

namespace didpix::raster {

/// Limit maximal clipped runs, total output corners and active tile streams.
/// For dense or run inputs the tile limit is unused. Memory is proportional
/// to these counts, never to the unoccupied portion of the grid.
struct ContourBudget {
    std::uint32_t runs;
    std::size_t vertices;
    std::size_t tiles = 0;
};

/// Trace the exact union of occupied unit cells in one half-open slice window.
/// Coordinates are global XY grid corners. Outside the window is background.
/// Shells have positive signed area, holes negative. Collinear intermediate
/// points and repeated closing vertices are omitted. Four-connected foreground
/// components remain separate at diagonal contacts. Rings may meet at points.
/// Components are ordered by the first occupied cell in row-major order.
/// Throws length_error on budget exhaustion and runtime_error on cancellation.
/// Empty windows return no polygons. No partial result is published.
[[nodiscard]] geo::Polys contours(const mask::Dense &input, mask::Window window,
                                  ContourBudget budget, const std::stop_token &stop = {});

/// Trace cell edges in global coordinates from clipped foreground runs.
[[nodiscard]] geo::Polys contours(const mask::Runs &input, mask::Window window,
                                  ContourBudget budget, const std::stop_token &stop = {});

/// Join tile seams before classifying outer boundaries and holes.
[[nodiscard]] geo::Polys contours(const mask::Tiles &input, mask::Window window,
                                  ContourBudget budget, const std::stop_token &stop = {});

} // namespace didpix::raster
