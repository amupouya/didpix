#include "audit_sweep.hpp"
#include <didpix/raster/audit.hpp>
#include <algorithm>

namespace didpix::raster {

namespace {

Topology topology(geo::PolyView region) {
    Topology t{region.size(), 0};
    for (const auto &part : region) {
        t.holes += part.holes.size();
    }
    return t;
}

// Measure the fragments themselves. Subtracting nearly equal total areas
// would erase small missing islands far below the area of the full scene.
double outside(geo::PolyView a, geo::PolyView b) {
    if (a.empty()) {
        return 0;
    }
    if (b.empty()) {
        return geo::area(a);
    }
    return geo::area(geo::difference(a, b));
}

detail::Loss losses(geo::PolyView visible, geo::PolyView observed, bool validated,
                    const std::stop_token &stop) {
    if (!visible.empty() && !observed.empty()) {
        if (!validated) {
            if (auto check = geo::validate(visible); check.issue != geo::PolyIssue::none) {
                throw std::invalid_argument(check.reason);
            }
        }
        if (auto loss = detail::sweep(visible, observed, stop)) {
            return *loss;
        }
        mask::checkpoint(stop);
    }
    const double missing = outside(visible, observed);
    mask::checkpoint(stop);
    return {missing, outside(observed, visible)};
}

Audit compare(geo::PolyView source, geo::PolyView observed, mask::Window window,
              const std::stop_token &stop) {
    mask::checkpoint(stop);
    const auto [lo, hi] = window;
    Audit report{};
    report.source = topology(source);
    report.sampled = topology(observed);
    if (lo.x == hi.x || lo.y == hi.y || lo.z == hi.z) {
        report.clipped_area = geo::area(source);
        mask::checkpoint(stop);
        return report;
    }
    const double l = lo.x, t = lo.y, r = hi.x, b = hi.y;
    const auto inside = [&](geo::Point2 p) { return p.x >= l && p.x <= r && p.y >= t && p.y <= b; };
    geo::Polys crop;
    geo::PolyView visible = source;
    // A convex window containing every shell vertex contains all of the
    // valid region. Clipping validates the input when a crop is needed.
    for (const auto &part : source) {
        if (std::all_of(part.shell.begin(), part.shell.end(), inside)) {
            continue;
        }
        crop = geo::clip(source, {l, t, r, b});
        visible = crop;
        mask::checkpoint(stop);
        const geo::Polygon frame{{{l, t}, {r, t}, {r, b}, {l, b}}, {}};
        report.clipped_area = outside(source, {&frame, 1});
        break;
    }
    report.visible = topology(visible);
    mask::checkpoint(stop);
    const auto loss = losses(visible, observed, !crop.empty(), stop);
    report.missing_area = loss.missing;
    report.added_area = loss.added;
    mask::checkpoint(stop);
    return report;
}

} // namespace

Audit audit(geo::PolyView source, const mask::Dense &actual, mask::Window window,
            ContourBudget budget, const std::stop_token &stop) {
    return compare(source, contours(actual, window, budget, stop), window, stop);
}

Audit audit(geo::PolyView source, const mask::Runs &actual, mask::Window window,
            ContourBudget budget, const std::stop_token &stop) {
    return compare(source, contours(actual, window, budget, stop), window, stop);
}

Audit audit(geo::PolyView source, const mask::Tiles &actual, mask::Window window,
            ContourBudget budget, const std::stop_token &stop) {
    return compare(source, contours(actual, window, budget, stop), window, stop);
}

} // namespace didpix::raster
