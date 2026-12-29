#include "coco.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::coco {
namespace {
using namespace detail;
Imported object(Id image, Id category, const Destination &d, bool crowd, bool result,
                std::optional<double> score) {
    if (image != d.image || category != d.category || d.space.kind != ann::SpaceKind::edges) {
        throw std::invalid_argument("Mismatched COCO destination");
    }
    ann::Object o{d.object,
                  d.sample,
                  d.schema,
                  {{d.label, {}, false, score}},
                  ann::Subject::instance,
                  ann::Origin::imported,
                  result ? ann::Layer::reference : ann::Layer::annotation,
                  crowd};
    return {std::move(o), {}};
}
void unique(const Destination &d) {
    std::vector<ann::ShapeId> ids(d.regions.begin(), d.regions.end());
    if (d.box) {
        ids.push_back(*d.box);
    }
    if (d.joints) {
        ids.push_back(*d.joints);
    }
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Duplicate COCO attachment");
    }
}
void require(bool ok) {
    if (!ok) {
        throw std::invalid_argument("Missing or incompatible COCO shape binding");
    }
}
} // namespace
Rle pack(const mask::Runs &mask, bool compressed, const rle::Limits &l) {
    auto counts = rle::coco(mask, l);
    if (compressed) {
        return {mask.shape(), rle::pack(counts, mask.shape(), l)};
    }
    return {mask.shape(), std::move(counts)};
}
Imported attach(const Annotation &a, Task task, const Destination &d, const Limits &l) {
    poll(l);
    limit(d.regions.size() > l.segments || a.points.size() > l.vertices);
    require(task >= Task::instances && task <= Task::poses && task != Task::panoptic);
    require(a.box.has_value() == d.box.has_value());
    require((task == Task::poses || task == Task::keypoints) == !a.points.empty());
    require(results(task) ? a.score.has_value() : a.id.has_value());
    require(task == Task::poses || task == Task::masks || a.box.has_value());
    require(task != Task::masks || std::holds_alternative<Rle>(a.segmentation));
    unique(d);
    auto out = object(a.image, a.category, d, a.crowd.value_or(false), results(task), a.score);
    auto add = [&](ann::ShapeId id, ann::Geometry g) {
        out.shapes.push_back({id, d.object, d.revision, d.space, std::move(g)});
    };
    if (a.box) {
        require(geo::validate(*a.box).issue == geo::BoxIssue::none);
        add(*d.box, geo::convert<geo::XYXY>(*a.box));
    }
    if (auto r = std::get_if<Rle>(&a.segmentation)) {
        require(d.regions.size() == 1);
        frame(r->shape, l);
        add(d.regions[0],
            ann::Region{unpack(
                *r, {.counts = l.values, .runs = l.runs, .bytes = l.record, .stop = l.stop})});
    } else if (auto parts = std::get_if<Parts>(&a.segmentation)) {
        require(parts->size() == d.regions.size());
        size_t remaining = l.vertices;
        for (size_t i = 0; i < parts->size(); ++i) {
            poll(l);
            limit((*parts)[i].size() > remaining);
            remaining -= (*parts)[i].size();
            geo::Polys poly(1);
            poly[0].shell = (*parts)[i];
            require(geo::validate(poly).issue == geo::PolyIssue::none);
            add(d.regions[i], std::move(poly));
        }
    } else {
        require(d.regions.empty());
    }
    if (!a.points.empty()) {
        require(d.joints && d.skeleton && a.points.size() == d.skeleton->points().size());
        ann::Joints2 joints;
        joints.reserve(a.points.size());
        for (size_t i = 0; i < a.points.size(); ++i) {
            if (!(i % 2048)) {
                poll(l);
            }
            auto &p = a.points[i];
            require(std::isfinite(p.point.x) && std::isfinite(p.point.y) && std::isfinite(p.third));
            if (task == Task::keypoints) {
                if (!p.third) {
                    continue;
                }
                require(p.third == 1 || p.third == 2);
            }
            joints.push_back({d.skeleton->points()[i].id, p.point});
        }
        if (task == Task::keypoints) {
            require(a.visible == joints.size());
        }
        if (!joints.empty()) {
            add(*d.joints, std::move(joints));
        }
    } else {
        require(!d.joints);
    }
    return out;
}
Imported attach(Id image, const Segment &s, mask::Runs cells, const Destination &d,
                const Limits &l) {
    require(d.regions.size() == 1 && !d.joints && d.box);
    unique(d);
    verify(cells.shape(), {&s, 1}, {&cells, 1}, l);
    auto out = object(image, s.category, d, s.crowd, false, {});
    out.shapes.push_back({*d.box, d.object, d.revision, d.space, geo::convert<geo::XYXY>(s.box)});
    out.shapes.push_back({d.regions[0], d.object, d.revision, d.space,
                          ann::Region{std::move(cells), ann::MaskKind::panoptic, s.id}});
    return out;
}
} // namespace didpix::fmt::coco
