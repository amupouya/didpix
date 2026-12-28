#include "coords_rows.hpp"

namespace didpix::geo {

namespace {

template <class Point>
std::optional<Nearest> search(Point query, std::span<const Point> candidates, Presence mask) {
    require_finite(query);
    check_presence(mask, candidates.size());
    std::optional<Nearest> best;
    bool overflow = false;
    // Even after an exact match, later rows still require validation.
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        if (!point_detail::checked_present(candidates, mask, i)) {
            continue;
        }
        const double d = point_detail::norm(query, candidates[i]);
        // An overflowing candidate loses to every representable distance.
        if (!std::isfinite(d)) {
            overflow = true;
        } else if (!best || d < best->distance) {
            best = Nearest{i, d};
        }
    }
    if (!best && overflow) {
        throw std::range_error("Nearest distance is not representable");
    }
    return best;
}

} // namespace

std::optional<Nearest> nearest(Point2 query, std::span<const Point2> candidates, Presence mask) {
    return search(query, candidates, mask);
}

std::optional<Nearest> nearest(Point3 query, std::span<const Point3> candidates, Presence mask) {
    return search(query, candidates, mask);
}

} // namespace didpix::geo
