#include "coco.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::coco {

namespace {

using namespace detail;

Imported object(Id image, Id category, const Destination &destination, bool crowd, bool result,
                std::optional<double> score) {
    if (image != destination.image || category != destination.category ||
        destination.space.kind != ann::SpaceKind::edges) {
        throw std::invalid_argument("Mismatched COCO destination");
    }
    ann::Object o{destination.object,
                  destination.sample,
                  destination.schema,
                  {{destination.label, {}, false, score}},
                  ann::Subject::instance,
                  ann::Origin::imported,
                  result ? ann::Layer::reference : ann::Layer::annotation,
                  crowd};
    return {std::move(o), {}};
}

// The box, joints and each disconnected region share a single shape ID namespace.
void unique(const Destination &destination) {
    std::vector<ann::ShapeId> ids(destination.regions.begin(), destination.regions.end());
    if (destination.box) {
        ids.push_back(*destination.box);
    }
    if (destination.joints) {
        ids.push_back(*destination.joints);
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

Rle pack(const mask::Runs &mask, bool compressed, const rle::Limits &limits) {
    auto counts = rle::coco(mask, limits);
    if (compressed) {
        return {mask.shape(), rle::pack(counts, mask.shape(), limits)};
    }
    return {mask.shape(), std::move(counts)};
}

Imported attach(const Annotation &annotation, Task task, const Destination &destination,
                const Limits &limits) {
    poll(limits);
    limit(destination.regions.size() > limits.segments ||
          annotation.points.size() > limits.vertices);
    require(task >= Task::instances && task <= Task::poses && task != Task::panoptic);
    require(annotation.box.has_value() == destination.box.has_value());
    require((task == Task::poses || task == Task::keypoints) == !annotation.points.empty());
    require(results(task) ? annotation.score.has_value() : annotation.id.has_value());
    require(task == Task::poses || task == Task::masks || annotation.box.has_value());
    require(task != Task::masks || std::holds_alternative<Rle>(annotation.segmentation));
    unique(destination);
    auto out = object(annotation.image, annotation.category, destination,
                      annotation.crowd.value_or(false), results(task), annotation.score);
    auto add = [&](ann::ShapeId id, ann::Geometry g) {
        out.shapes.push_back(
            {id, destination.object, destination.revision, destination.space, std::move(g)});
    };
    if (annotation.box) {
        require(geo::validate(*annotation.box).issue == geo::BoxIssue::none);
        add(*destination.box, geo::convert<geo::XYXY>(*annotation.box));
    }
    if (auto r = std::get_if<Rle>(&annotation.segmentation)) {
        require(destination.regions.size() == 1);
        frame(r->shape, limits);
        add(destination.regions[0], ann::Region{unpack(*r, {.counts = limits.values,
                                                            .runs = limits.runs,
                                                            .bytes = limits.record,
                                                            .stop = limits.stop})});
    } else if (auto parts = std::get_if<Parts>(&annotation.segmentation)) {
        require(parts->size() == destination.regions.size());
        size_t remaining = limits.vertices;
        for (size_t i = 0; i < parts->size(); ++i) {
            poll(limits);
            limit((*parts)[i].size() > remaining);
            remaining -= (*parts)[i].size();
            geo::Polys poly(1);
            poly[0].shell = (*parts)[i];
            require(geo::validate(poly).issue == geo::PolyIssue::none);
            add(destination.regions[i], std::move(poly));
        }
    } else {
        require(destination.regions.empty());
    }
    if (!annotation.points.empty()) {
        require(destination.joints && destination.skeleton &&
                annotation.points.size() == destination.skeleton->points().size());
        ann::Joints2 joints;
        joints.reserve(annotation.points.size());
        for (size_t i = 0; i < annotation.points.size(); ++i) {
            if (!(i % 2048)) {
                poll(limits);
            }
            auto &p = annotation.points[i];
            require(std::isfinite(p.point.x) && std::isfinite(p.point.y) && std::isfinite(p.third));
            if (task == Task::keypoints) {
                if (!p.third) {
                    continue;
                }
                require(p.third == 1 || p.third == 2);
            }
            joints.push_back({destination.skeleton->points()[i].id, p.point});
        }
        if (task == Task::keypoints) {
            require(annotation.visible == joints.size());
        }
        if (!joints.empty()) {
            add(*destination.joints, std::move(joints));
        }
    } else {
        require(!destination.joints);
    }
    return out;
}

Imported attach(Id image, const Segment &segment, mask::Runs cells, const Destination &destination,
                const Limits &limits) {
    require(destination.regions.size() == 1 && !destination.joints && destination.box);
    unique(destination);
    verify(cells.shape(), {&segment, 1}, {&cells, 1}, limits);
    auto out = object(image, segment.category, destination, segment.crowd, false, {});
    out.shapes.push_back({*destination.box, destination.object, destination.revision,
                          destination.space, geo::convert<geo::XYXY>(segment.box)});
    out.shapes.push_back({destination.regions[0], destination.object, destination.revision,
                          destination.space,
                          ann::Region{std::move(cells), ann::MaskKind::panoptic, segment.id}});
    return out;
}

} // namespace didpix::fmt::coco
