#pragma once

/// @file
/// @brief Prepare bounded continuous strokes and explicit instance mask operations.

#include <didpix/mask/edit.hpp>
#include <didpix/mask/components.hpp>
#include <didpix/geo/polys.hpp>

namespace didpix::apps::annotator {

struct Brush {
    std::uint32_t radius;
    mask::Brush kind = mask::Brush::disk;
    std::size_t stamps = 1u << 20, rows = 1u << 22;
};

/// Interpolate along the dominant axis with integer nearest rounding.
/// Disks stay in one slice. Spheres can traverse a volume.
[[nodiscard]] mask::Runs stroke(mask::Shape shape, std::span<const mask::Cell> path, Brush brush,
                                std::stop_token stop = {});
/// Rasterize the selected polygon window without flattening other instances.
[[nodiscard]] mask::Runs fill(geo::PolyView region, mask::Shape shape, mask::Window window,
                              std::size_t vertices, std::size_t runs, std::stop_token stop = {});

struct Split {
    mask::Runs selected, remaining;
};

/// Extract the connected component under the seed after any eraser cut.
[[nodiscard]] Split split(const mask::Runs &layer, mask::Cell seed, mask::Connectivity connectivity,
                          mask::LabelBudget budget, std::stop_token stop = {});
[[nodiscard]] mask::Runs merge(const mask::Runs &a, const mask::Runs &b, std::size_t runs,
                               std::stop_token stop = {});

} // namespace didpix::apps::annotator
