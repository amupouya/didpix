#pragma once

/// @file
/// @brief Binary brush strokes and reversible sparse tile patches.

#include <didpix/mask/tiles.hpp>

namespace didpix::mask {

/// Add covered cells to the foreground or remove them.
enum class Ink : std::uint8_t { paint, erase };

/// Choose a planar disk or a volumetric sphere.
enum class Brush : std::uint8_t { disk, sphere };

/// Radius is measured in cells and includes the boundary.
struct Stamp {
    Cell center;
    std::uint32_t radius;
};

/// Union of closed, integer-radius stamps at supplied cell centers. The
/// disk stays on its own slice. Clipping is to the grid. A zero radius
/// selects one cell. Limit raw scanlines before sorting and merging.
[[nodiscard]] Runs brush(Shape shape, std::span<const Stamp> stamps, Brush kind,
                         std::size_t max_rows, const std::stop_token &stop = {});

/// Preview a binary edit without changing its inputs.
[[nodiscard]] Runs edit(const Runs &source, const Runs &ink, Ink action, std::size_t max_runs,
                        const std::stop_token &stop = {});

/// Write the edited binary grid into caller-provided storage.
void edit(const Dense &source, const Dense &ink, Ink action, const Writable &output,
          const std::stop_token &stop = {});

/// Tile-local changed cells only. No history, label identity or storage
/// revision is owned here. Retain the patch to undo a single gesture.
struct Patch {
    Shape shape, block;
    Ink action;
    std::vector<Tile> changes;
};

/// Charge tile count and total spans separately for ink and changed output.
[[nodiscard]] Patch preview(const Tiles &source, const Runs &ink, Ink action, TileBudget budget,
                            const std::stop_token &stop = {});

/// Check expected binary states and stage only affected tiles. Reversed
/// application restores the changed cells. A mismatch, invalid request,
/// cancellation or exceeded replacement budget leaves the grid unchanged.
void apply(Tiles &target, const Patch &patch, TileBudget budget, bool reverse = false,
           const std::stop_token &stop = {});

} // namespace didpix::mask
