#pragma once

/// @file
/// @brief Optional measurements of loss at the vector and raster boundary.

#include <didpix/raster/contours.hpp>

namespace didpix::raster {

/// Descriptive counts, not a proof of geometric or topological equivalence.
struct Topology {
    std::size_t components, holes;
    bool operator==(const Topology &) const = default;
};

/// Areas are in squared grid units. Clipping is excluded from missing area.
/// Compare source to visible for clipping effects, then visible to sampled
/// for losses inside the window. A zero-extent window clips the whole source.
struct Audit {
    double clipped_area; ///< Source outside the requested window.
    double missing_area; ///< Visible source not covered by occupied cells.
    double added_area;   ///< Occupied cell area outside the visible source.
    Topology source, visible, sampled;
};

/// Optional inspection of an actual mask against a continuous reference.
/// Reads only the requested slice window. No rerasterization or repair.
/// The contour limits apply to extracting the observed boundary. The area
/// sweep uses scratch space linear in boundary size. Ambiguous or expensive
/// sweeps defer to geo's polygon overlay with its own temporary storage.
[[nodiscard]] Audit audit(geo::PolyView source, const mask::Dense &actual, mask::Window window,
                          ContourBudget budget, const std::stop_token &stop = {});

/// Compare recorded runs with the visible polygon inside the selected window.
[[nodiscard]] Audit audit(geo::PolyView source, const mask::Runs &actual, mask::Window window,
                          ContourBudget budget, const std::stop_token &stop = {});

/// Compare tiled occupancy with the polygon across tile boundaries.
[[nodiscard]] Audit audit(geo::PolyView source, const mask::Tiles &actual, mask::Window window,
                          ContourBudget budget, const std::stop_token &stop = {});

} // namespace didpix::raster
