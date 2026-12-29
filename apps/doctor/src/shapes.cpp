#include <didpix/apps/doctor/shapes.hpp>
#include "inspection.hpp"
#include <didpix/geo/obb.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/mask/measure.hpp>
#include <algorithm>
#include <cmath>
#include <tuple>

namespace didpix::apps::doctor {
namespace {
void threshold(double value) {
    if (!std::isfinite(value) || value < 0) {
        throw std::invalid_argument("Invalid size threshold");
    }
}

void size(Report &r, Location where, double actual, double minimum) {
    if (actual < minimum) {
        r.add(Rule::small, where, actual, minimum);
    }
}

void measure(Report &r, Location where, const ann::Geometry &geometry, Minimum minimum) {
    if (auto region = std::get_if<ann::Region>(&geometry)) {
        if (!minimum.cells) {
            return;
        }
        const auto cells = mask::count(region->cells, r.limits().stop);
        if (cells < minimum.cells) {
            r.add(Rule::small, where, double(cells), double(minimum.cells));
        }
    } else if (auto box = std::get_if<geo::Cuboid>(&geometry)) {
        if (minimum.volume > 0) {
            size(r, where, geo::volume(*box), minimum.volume);
        }
    } else if (minimum.area > 0) {
        if (auto b = std::get_if<geo::XYXY>(&geometry)) {
            size(r, where, geo::measure(*b).area, minimum.area);
        }
        if (auto obb = std::get_if<geo::OBB>(&geometry)) {
            size(r, where, geo::area(*obb), minimum.area);
        }
        if (auto poly = std::get_if<geo::Polys>(&geometry)) {
            size(r, where, geo::area(*poly), minimum.area);
        }
    }
}
} // namespace

void boxes(Report &r, data::Ref sample, std::span<const Box> items, geo::XYXY bounds,
           double min_area) {
    r.require(sample);
    threshold(min_area);
    if (geo::validate(bounds).issue != geo::BoxIssue::none) {
        throw std::invalid_argument("Invalid box window");
    }
    Inspection check_run(r, Check::boxes, items.size());
    std::size_t bytes = 0;
    r.limits().charge(bytes, items.size(), sizeof(std::size_t));
    std::vector<std::size_t> order;
    order.reserve(items.size());
    for (std::size_t i = 0; i < items.size(); ++i) {
        r.limits().check();
        const auto &box = items[i];
        Location where{sample, box.id, box.label, box.focus};
        auto check = geo::validate(box.value, bounds);
        if (check.issue != geo::BoxIssue::none) {
            r.add(check.issue == geo::BoxIssue::nonfinite ? Rule::nonfinite : Rule::invalid_shape,
                  where);
            continue;
        }
        if (!*check.in_bounds) {
            r.add(Rule::outside, where);
        }
        if (min_area > 0) {
            size(r, where, geo::measure(box.value).area, min_area);
        }
        order.push_back(i);
    }

    // Only finite boxes enter the ordering. The least shape ID is the stable witness.
    auto key = [&](auto i) {
        const auto &b = items[i];
        return std::tuple{b.focus.document, b.label,    b.value.x1,
                          b.value.y1,       b.value.x2, b.value.y2};
    };
    std::ranges::sort(order, {}, [&](auto i) { return std::tuple{key(i), items[i].id, i}; });
    for (std::size_t i = 0; i < order.size();) {
        auto first = order[i++];
        while (i < order.size() && key(order[i]) == key(first)) {
            const auto &b = items[order[i++]];
            r.add(Rule::duplicate_shape, {sample, b.id, items[first].id, b.focus});
        }
    }
}

void shapes(Report &r, data::Ref sample, data::Id document, std::span<const ann::Attachment> items,
            const ann::ShapeSource &source, Minimum minimum) {
    r.require(sample);
    threshold(minimum.area);
    threshold(minimum.volume);
    Inspection check_run(r, Check::shapes, items.size());
    for (const auto &item : items) {
        r.limits().check();
        Location where{sample, item.id, {}, data::Focus{document, item.object}};
        try {
            if (!ann::validate(item, source)) {
                r.add(Rule::outside, where);
            }
            measure(r, where, item.geometry, minimum);
        } catch (const std::invalid_argument &) {
            r.add(Rule::invalid_shape, where);
        } catch (const std::range_error &) {
            r.add(Rule::invalid_shape, where);
        }
    }
}

} // namespace didpix::apps::doctor
