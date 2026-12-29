#pragma once

/// @file
/// @brief Edit polygon rings and snap vertices to a bounded image edge map.

#include <didpix/geo/polys.hpp>
#include <didpix/img/view.hpp>

namespace didpix::apps::annotator {

enum class Vertex { insert, move, remove };

struct Ring {
    std::size_t polygon;
    std::optional<std::size_t> hole = {};
};

/// Vertex ordinals exclude a repeated closing point. Invalid topology
/// fails without mutating the caller's region. Move storage for a draft.
[[nodiscard]] geo::Polys vertex(geo::Polys region, Ring ring, std::size_t index, Vertex action,
                                geo::Point2 point = {});
/// Append a hole or remove the selected one and validate all components.
[[nodiscard]] geo::Polys hole(geo::Polys region, std::size_t polygon, geo::Ring boundary);
[[nodiscard]] geo::Polys remove_hole(geo::Polys region, Ring ring);
/// Search nonzero gray u8 edge pixels in the supplied crop. Return the
/// nearest global pixel center. Equal distances favor the first scan row.
[[nodiscard]] std::optional<geo::Point2> snap(img::View edges, geo::Point2 origin,
                                              geo::Point2 cursor, double radius,
                                              std::size_t max_pixels = 1u << 20);

} // namespace didpix::apps::annotator
