#include "labelme.hpp"
#include <algorithm>
#include <map>
#include <cmath>

namespace didpix::fmt::labelme {
std::vector<size_t> groups(std::span<const Shape> shapes, const Limits &l) {
    detail::poll(l);
    detail::limit(shapes.size() > l.shapes);
    using Key = std::pair<std::string_view, std::variant<int64_t, std::string_view>>;
    std::map<Key, size_t> table;
    std::vector<size_t> out;
    out.reserve(shapes.size());
    size_t next = 0;
    for (auto &s : shapes) {
        detail::poll(l);
        if (s.group.index() < 2) {
            out.push_back(next++);
            continue;
        }
        Key key{s.label, int64_t(0)};
        if (auto id = std::get_if<int64_t>(&s.group)) {
            key.second = *id;
        } else {
            key.second = std::string_view(std::get<std::string>(s.group));
        }
        auto [it, inserted] = table.emplace(key, next);
        next += inserted;
        out.push_back(it->second);
    }
    return out;
}
mask::Window crop(const Shape &s, mask::Shape extent) {
    if (s.kind != Kind::mask || s.points.size() != 2 || extent.depth != 1) {
        throw Invalid("mask window");
    }
    auto a = s.points[0], b = s.points[1];
    for (double x : {a.x, a.y, b.x, b.y}) {
        if (!std::isfinite(x) || x < 0 || std::trunc(x) != x) {
            throw Invalid("mask endpoint");
        }
    }
    if (b.x < a.x || b.y < a.y || b.x >= extent.width || b.y >= extent.height) {
        throw Invalid("mask bounds");
    }
    return mask::rect(uint32_t(a.x), uint32_t(a.y), uint32_t(b.x) + 1, uint32_t(b.y) + 1);
}
Binding attach(const Shape &s, mask::Shape extent, const Ids &classes, const Scope &scope,
               const Destination &d, const Limits &l) {
    if (scope.kind != Entity::category || !d.subject.object ||
        d.space.kind != ann::SpaceKind::edges) {
        throw std::invalid_argument("Invalid LabelMe binding context");
    }
    detail::validate(s, extent, {}, l);
    Binding result;
    auto issue = [&](Change change, std::string path, std::string reason) {
        result.finding = Finding{{d.subject, std::move(path)}, change, std::move(reason)};
        return std::move(result);
    };
    auto item = classes.find(scope, s.label);
    if (!item) {
        return issue(Change::unresolved, "label", "Unknown label in this namespace");
    }
    result.label = item->local;
    auto bind = [&](ann::Geometry g) {
        result.attachment =
            ann::Attachment{d.shape, *d.subject.object, d.revision, d.space, std::move(g)};
    };
    switch (s.kind) {
    case Kind::circle:
        return issue(Change::unsupported, "circle", "No analytic circle attachment");
    case Kind::point:
        if (!d.landmark) {
            return issue(Change::unresolved, "point", "A landmark ID is required");
        }
        bind(ann::Joints2{{*d.landmark, s.points.front()}});
        break;
    case Kind::line:
    case Kind::linestrip:
        bind(s.points);
        break;
    case Kind::rectangle: {
        auto a = s.points[0], b = s.points[1];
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
        region[0].shell = s.points;
        if (geo::validate(region).issue != geo::PolyIssue::none) {
            return issue(Change::invalid, "polygon", "Invalid polygon topology");
        }
        bind(std::move(region));
        break;
    }
    case Kind::mask: {
        auto w = crop(s, extent);
        if (!d.decoded) {
            return issue(Change::unresolved, "mask", "Missing decoded mask crop");
        }
        if (d.decoded->shape() != mask::extent(extent, w)) {
            return issue(Change::invalid, "mask", "Unexpected mask extent");
        }
        mask::Builder builder(extent, l.values);
        for (auto r : d.decoded->spans()) {
            detail::poll(l);
            builder.append({0, r.y + w.begin.y, r.x0 + w.begin.x, r.x1 + w.begin.x});
        }
        bind(ann::Region{std::move(builder).finish()});
        break;
    }
    }
    return result;
}
} // namespace didpix::fmt::labelme
