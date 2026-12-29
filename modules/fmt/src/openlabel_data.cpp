#include "openlabel.hpp"
#include <charconv>
#include <algorithm>
#include <cmath>

namespace didpix::fmt::openlabel::detail {

namespace {

constexpr std::array<Text, 6> names{"object", "action", "event", "context", "relation", "tag"};

std::vector<Interval> intervals(const J &v) {
    std::vector<Interval> result;
    auto array = member(v, "frame_intervals");
    if (!array) {
        return result;
    }
    if (!array->IsArray()) {
        throw Invalid("frame intervals");
    }
    for (auto &entry : array->GetArray()) {
        auto &a = get(entry, "frame_start");
        auto &b = get(entry, "frame_end");
        if (!a.IsUint64() || !b.IsUint64() || b.GetUint64() < a.GetUint64()) {
            throw Invalid("frame interval bounds");
        }
        result.push_back({a.GetUint64(), b.GetUint64()});
    }
    std::ranges::sort(result, {}, &Interval::first);
    for (size_t i = 1; i < result.size(); ++i) {
        if (result[i - 1].last >= result[i].first) {
            throw Invalid("overlapping intervals");
        }
    }
    return result;
}

bool covers(const std::vector<Interval> &ranges, Id frame) {
    if (ranges.empty()) {
        return true;
    }
    auto it = std::ranges::upper_bound(ranges, frame, {}, &Interval::first);
    return it != ranges.begin() && std::prev(it)->last >= frame;
}

std::vector<Ref> agents(const J &v, const char *key) {
    std::vector<Ref> out;
    auto &array = get(v, key);
    if (!array.IsArray()) {
        throw Invalid(key);
    }
    for (auto &agent : array.GetArray()) {
        auto type = text(agent, "type", true);
        auto i = std::ranges::find(names, type);
        if (i == names.end()) {
            throw Invalid("relation target type");
        }
        out.push_back({Kind(i - names.begin()), text(agent, "uid", true)});
    }
    return out;
}

Geometry geometry(Text type, const J &data) {
    auto value = member(data, "val");
    if (!value || value->IsNull() || !value->IsArray()) {
        return {};
    }
    auto &a = *value;
    auto n = a.Size();
    auto number = [&](unsigned i) {
        if (i >= n || !a[i].IsNumber() || !std::isfinite(a[i].GetDouble())) {
            throw Invalid("geometry value");
        }
        return a[i].GetDouble();
    };
    if (type == "bbox" || type == "rbbox") {
        if (n != (type == "bbox" ? 4u : 5u) || number(2) <= 0 || number(3) <= 0) {
            throw Invalid("rectangle");
        }
        if (n == 5) {
            return geo::OBB{number(0), number(1), number(2), number(3), number(4)};
        }
        return geo::convert<geo::XYXY>(geo::CXCYWH{number(0), number(1), number(2), number(3)});
    }
    if (type == "cuboid") {
        if (n != 9 && n != 10) {
            throw Invalid("cuboid layout");
        }
        // Cuboid wire Euler values are rx,ry,rz. Transform Euler values
        // instead follow their explicitly declared rotation sequence.
        auto rotation = n == 9 ? euler({number(5), number(4), number(3)})
                               : quaternion(number(3), number(4), number(5), number(6));
        geo::Vec3 size{number(n - 3), number(n - 2), number(n - 1)};
        if (size.x <= 0 || size.y <= 0 || size.z <= 0) {
            throw Invalid("cuboid size");
        }
        return geo::Cuboid{{number(0), number(1), number(2)}, size, rotation};
    }
    if (type == "point2d") {
        return geo::Point2{number(0), number(1)};
    }
    if (type == "point3d") {
        return geo::Point3{number(0), number(1), number(2)};
    }
    if (type == "poly3d") {
        if (n % 3) {
            throw Invalid("3D polyline");
        }
        std::vector<geo::Point3> points;
        points.reserve(n / 3);
        for (unsigned i = 0; i < n; i += 3) {
            points.push_back({number(i), number(i + 1), number(i + 2)});
        }
        return points;
    }
    if (type == "poly2d") {
        auto mode = text(data, "mode", true);
        bool relative = mode == "MODE_POLY2D_RELATIVE";
        if (!relative && mode != "MODE_POLY2D_ABSOLUTE") {
            return {};
        }
        if (n % 2) {
            throw Invalid("2D polyline");
        }
        std::vector<geo::Point2> points;
        points.reserve(n / 2);
        for (unsigned i = 0; i < n; i += 2) {
            auto p = geo::Point2{number(i), number(i + 1)};
            if (relative && i) {
                p.x += points.front().x;
                p.y += points.front().y;
            }
            if (!geo::finite(p)) {
                throw Invalid("polyline coordinate");
            }
            points.push_back(p);
        }
        return points;
    }
    return {};
}

struct Parser {
    Index &ix;
    const Limits &limits;
    Evidence &out = ix.evidence;
    std::set<std::string, std::less<>> resources = {}, ontologies = {}, streams = {};
    using Field = std::pair<size_t, std::string>;
    std::set<Field> fixed = {};

    struct Pointer {
        std::string type;
        std::vector<Interval> ranges;
    };

    std::map<Field, Pointer> pointers = {};

    void data(size_t i, const J &v, std::optional<Id> frame) {
        auto &owner = out.elements[i];
        auto key = std::string(names[size_t(owner.ref.kind)]) + "_data";
        auto object = member(v, key.c_str());
        if (!object || owner.ref.kind == Kind::tag) {
            return;
        }
        std::set<std::string> seen;
        fields(object, [&](std::string type, const J &items) {
            if (!items.IsArray()) {
                throw Invalid("data array");
            }
            for (auto &item : items.GetArray()) {
                ix.item(limits);
                auto name = text(item, "name", true);
                Field id{i, name};
                if (!seen.insert(name).second || (frame && fixed.contains(id))) {
                    throw Invalid("conflicting static or dynamic data");
                }
                if (!frame) {
                    fixed.insert(id);
                }
                if (auto it = pointers.find(id); it != pointers.end()) {
                    auto &p = it->second;
                    if ((!p.type.empty() && type != p.type) ||
                        (frame && !covers(p.ranges, *frame)) || (!frame && !p.ranges.empty())) {
                        throw Invalid("data pointer mismatch");
                    }
                }
                auto space = text(item, "coordinate_system");
                if (space.empty()) {
                    space = owner.space;
                }
                auto g = geometry(type, item);
                auto status = g.index() ? Binding::geometry : Binding::evidence;
                if (!space.empty() && !ix.spaces.contains(space)) {
                    status = Binding::unresolved;
                }
                if (status == Binding::unresolved || owner.binding == Binding::evidence) {
                    owner.binding = status;
                }
                auto closed = member(item, "closed");
                out.data.push_back({owner.ref, frame, std::move(name), type, std::move(space),
                                    std::move(g), status,
                                    closed && closed->IsBool() && closed->GetBool()});
            }
        });
    }

    void define(Kind k, std::string id, const J &v) {
        ix.item(limits);
        Ref ref{k, std::move(id)};
        size_t i = out.elements.size();
        if (!ix.refs.emplace(ref, i).second) {
            throw Invalid("element id");
        }
        Element e{ref,
                  text(v, "name"),
                  text(v, "type", true),
                  text(v, "coordinate_system"),
                  text(v, "ontology_uid"),
                  named(member(v, "resource_uid")),
                  intervals(v),
                  {},
                  {}};
        if (!e.space.empty() && !ix.spaces.contains(e.space)) {
            e.binding = Binding::unresolved;
        }
        if (!e.ontology.empty() && !ontologies.contains(e.ontology)) {
            throw Invalid("ontology reference");
        }
        for (auto &r : e.resources) {
            if (!resources.contains(r.name)) {
                throw Invalid("resource reference");
            }
        }
        if (k == Kind::relation) {
            e.subjects = agents(v, "rdf_subjects");
            e.objects = agents(v, "rdf_objects");
        }
        out.elements.push_back(std::move(e));
        auto key = std::string(names[size_t(k)]) + "_data_pointers";
        fields(member(v, key.c_str()), [&](std::string name, const J &p) {
            pointers.emplace(Field{i, std::move(name)}, Pointer{text(p, "type"), intervals(p)});
        });
        data(i, v, {});
    }

    void dynamic(std::string name, const J &v) {
        ix.item(limits);
        Id id;
        auto r = std::from_chars(name.data(), name.data() + name.size(), id);
        if (r.ec != std::errc{} || r.ptr != name.data() + name.size() ||
            !covers(out.intervals, id)) {
            throw Invalid("frame id");
        }
        Frame frame{id, {}, {}, {}};
        if (auto props = member(v, "frame_properties")) {
            frame.streams = named(member(*props, "streams"));
            for (auto &s : frame.streams) {
                if (!streams.contains(s.name)) {
                    throw Invalid("stream reference");
                }
            }
            if (auto stamp = member(*props, "timestamp")) {
                frame.timestamp = json::dump(*stamp);
            }
            transforms(*props, id, ix, limits);
        }
        for (size_t i = 0; i < size_t(Kind::tag); ++i) {
            auto group = std::string(names[i]) + "s";
            fields(member(v, group.c_str()), [&](std::string uid, const J &entry) {
                ix.item(limits);
                Ref ref{Kind(i), std::move(uid)};
                auto it = ix.refs.find(ref);
                if (it == ix.refs.end() || !covers(out.elements[it->second].intervals, id)) {
                    throw Invalid("frame membership");
                }
                frame.elements.push_back(ref);
                data(it->second, entry, id);
            });
        }
        out.frames.push_back(std::move(frame));
    }

    void parse(const J &root) {
        for (auto &n : out.resources) {
            resources.insert(n.name);
        }
        for (auto &n : out.ontologies) {
            ontologies.insert(n.name);
        }
        for (auto &n : out.streams) {
            streams.insert(n.name);
        }
        out.intervals = intervals(root);
        for (size_t i = 0; i < names.size(); ++i) {
            auto group = std::string(names[i]) + "s";
            fields(member(root, group.c_str()),
                   [&](std::string id, const J &v) { define(Kind(i), std::move(id), v); });
        }
        // Directed semantic relations can form cycles. Only reference
        // existence is required here, unlike the coordinate parent tree.
        for (auto &e : out.elements) {
            for (auto list : {&e.subjects, &e.objects}) {
                for (auto &ref : *list) {
                    if (!ix.refs.contains(ref)) {
                        throw Invalid("relation reference");
                    }
                }
            }
        }
        fields(member(root, "frames"),
               [&](std::string name, const J &v) { dynamic(std::move(name), v); });
        std::ranges::sort(out.frames, {}, &Frame::index);
        if (std::ranges::adjacent_find(out.frames, {}, &Frame::index) != out.frames.end()) {
            throw Invalid("duplicate frame id");
        }
    }
};

} // namespace

void elements(const J &root, Index &ix, const Limits &limits) {
    Parser{ix, limits}.parse(root);
}

} // namespace didpix::fmt::openlabel::detail
