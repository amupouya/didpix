#include "labelme.hpp"
#include <algorithm>
#include <map>
#include <cmath>

namespace didpix::fmt::labelme {

std::vector<size_t> groups(std::span<const Shape> shapes, const Limits &limits) {
    detail::poll(limits);
    detail::limit(shapes.size() > limits.shapes);
    using Key = std::pair<std::string_view, std::variant<int64_t, std::string_view>>;
    std::map<Key, size_t> table;
    std::vector<size_t> out;
    out.reserve(shapes.size());
    size_t next = 0;
    for (auto &shape : shapes) {
        detail::poll(limits);
        if (shape.group.index() < 2) {
            out.push_back(next++);
            continue;
        }
        Key key{shape.label, int64_t(0)};
        if (auto id = std::get_if<int64_t>(&shape.group)) {
            key.second = *id;
        } else {
            key.second = std::string_view(std::get<std::string>(shape.group));
        }
        auto [it, inserted] = table.emplace(key, next);
        next += inserted;
        out.push_back(it->second);
    }
    return out;
}

mask::Window crop(const Shape &shape, mask::Shape extent) {
    if (shape.kind != Kind::mask || shape.points.size() != 2 || extent.depth != 1) {
        throw Invalid("mask window");
    }
    auto a = shape.points[0], b = shape.points[1];
    for (double x : {a.x, a.y, b.x, b.y}) {
        if (!std::isfinite(x) || x < 0 || std::trunc(x) != x) {
            throw Invalid("mask endpoint");
        }
    }

    // Validate the inclusive final pixel before converting it to the exclusive end of a native
    // crop.
    if (b.x < a.x || b.y < a.y || b.x >= extent.width || b.y >= extent.height) {
        throw Invalid("mask bounds");
    }
    return mask::rect(uint32_t(a.x), uint32_t(a.y), uint32_t(b.x) + 1, uint32_t(b.y) + 1);
}

Binding attach(const Shape &shape, mask::Shape extent, const Ids &classes, const Scope &scope,
               const Destination &destination, const Limits &limits) {
    if (scope.kind != Entity::category || !destination.subject.object ||
        destination.space.kind != ann::SpaceKind::edges) {
        throw std::invalid_argument("Invalid LabelMe binding context");
    }
    detail::validate(shape, extent, {}, limits);
    Binding result;
    auto issue = [&](Change change, std::string path, std::string reason) {
        result.finding = Finding{{destination.subject, std::move(path)}, change, std::move(reason)};
        return std::move(result);
    };
    auto item = classes.find(scope, shape.label);
    if (!item) {
        return issue(Change::unresolved, "label", "Unknown label in this namespace");
    }
    result.label = item->local;
    auto bind = [&](ann::Geometry geometry) {
        result.attachment =
            ann::Attachment{destination.shape, *destination.subject.object, destination.revision,
                            destination.space, std::move(geometry)};
    };
    switch (shape.kind) {
    case Kind::circle:
        return issue(Change::unsupported, "circle", "No analytic circle attachment");
    case Kind::point:
        if (!destination.landmark) {
            return issue(Change::unresolved, "point", "A landmark ID is required");
        }
        bind(ann::Joints2{{*destination.landmark, shape.points.front()}});
        break;
    case Kind::line:
    case Kind::linestrip:
        bind(shape.points);
        break;
    case Kind::rectangle: {
        auto a = shape.points[0], b = shape.points[1];
        geo::XYXY box{std::min(a.x, b.x), std::min(a.y, b.y), std::max(a.x, b.x),
                      std::max(a.y, b.y)};
        if (geo::validate(box).issue != geo::BoxIssue::none) {
            return issue(Change::invalid, "rectangle", "Empty rectangle");
        }
        bind(box);
        break;
    }
    case Kind::polygon: {
        geo::Polys region(1);
        region[0].shell = shape.points;
        if (geo::validate(region).issue != geo::PolyIssue::none) {
            return issue(Change::invalid, "polygon", "Invalid polygon topology");
        }
        bind(std::move(region));
        break;
    }
    case Kind::mask: {
        auto window = crop(shape, extent);
        if (!destination.decoded) {
            return issue(Change::unresolved, "mask", "Missing decoded mask crop");
        }
        if (destination.decoded->shape() != mask::extent(extent, window)) {
            return issue(Change::invalid, "mask", "Unexpected mask extent");
        }
        mask::Builder builder(extent, limits.values);
        for (auto run : destination.decoded->spans()) {
            detail::poll(limits);
            builder.append(
                {0, run.y + window.begin.y, run.x0 + window.begin.x, run.x1 + window.begin.x});
        }
        bind(ann::Region{std::move(builder).finish()});
        break;
    }
    }
    return result;
}

} // namespace didpix::fmt::labelme
