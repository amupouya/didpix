#include "yolo.hpp"
#include <algorithm>

namespace didpix::fmt::yolo {

namespace {

ann::Object label(ann::ObjectKey id, ann::SampleId sample, ann::SchemaVersion schema,
                  ann::ClassId category, ann::Subject subject, std::optional<double> score = {}) {
    return {id,
            sample,
            schema,
            {{category, {}, false, score}},
            subject,
            ann::Origin::imported,
            score ? ann::Layer::reference : ann::Layer::annotation};
}

template <class T>
void unique(std::vector<T> &keys) {
    std::ranges::sort(keys);
    if (std::ranges::adjacent_find(keys) != keys.end()) {
        throw std::invalid_argument("Duplicate destination ID");
    }
}

} // namespace

ann::Object classify(const Member &member, const Classes &classes, ann::SampleId sample,
                     ann::SchemaVersion schema, ann::ObjectKey id) {
    auto category = member.category ? classes.decode(*member.category) : std::nullopt;
    if (!category) {
        throw std::invalid_argument("Missing directory class binding");
    }
    return label(id, sample, schema, *category, ann::Subject::sample);
}

Imported attach(const yolo_txt::Batch &b, const Classes &classes, geo::Size2 extent,
                const Document &document, std::span<const Destination> ids,
                const yolo_txt::Limits &limits) {
    using T = yolo_txt::Task;
    auto task = b.grammar.task;
    if (ids.size() != b.rows.size() || document.space.kind != ann::SpaceKind::edges ||
        (task == T::pose &&
         (!document.skeleton || document.skeleton->points().size() != b.grammar.joints))) {
        throw std::invalid_argument("Incorrect destination space, identities or skeleton");
    }

    // Resolve the entire wire batch before creating attachments so row order remains aligned
    // with the supplied destination IDs.
    auto p = yolo::bind(b, classes, extent, limits);
    std::vector<ann::ObjectId> objects;
    std::vector<ann::ShapeId> shapes;
    objects.reserve(ids.size());
    shapes.reserve(ids.size());
    for (size_t i = 0; i < ids.size(); ++i) {
        detail::poll(limits.stop);
        if (p.rows[i].issue != Issue::none || ids[i].joints.has_value() != (task == T::pose)) {
            throw std::invalid_argument("Unresolved label or invalid shape IDs");
        }
        objects.push_back(ids[i].object.id);
        shapes.push_back(ids[i].shape);
        if (ids[i].joints) {
            shapes.push_back(*ids[i].joints);
        }
    }
    unique(objects);
    unique(shapes);
    Imported out;
    out.objects.reserve(ids.size());
    out.shapes.reserve(shapes.size());
    for (size_t i = 0; i < ids.size(); ++i) {
        detail::poll(limits.stop);
        auto &row = b.rows[i];
        auto &id = ids[i];
        out.objects.push_back(label(id.object, document.sample, document.schema,
                                    *p.rows[i].category, ann::Subject::instance,
                                    b.grammar.scored ? std::optional(b.scores[i]) : std::nullopt));
        auto add = [&](ann::ShapeId shape, ann::Geometry g) {
            out.shapes.push_back(
                {shape, id.object, document.revision, document.space, std::move(g)});
        };
        if (task == T::obb) {
            add(id.shape, *p.rows[i].rectangle);
        } else if (task == T::segment) {
            auto vertices = std::span(p.points).subspan(row.first, row.count);
            geo::Polys polys(1);
            polys.front().shell.assign(vertices.begin(), vertices.end());
            add(id.shape, std::move(polys));
        } else {
            add(id.shape, p.boxes[i]);
            if (task == T::pose) {
                ann::Joints2 joints;
                joints.reserve(row.count);
                for (size_t j = 0; j < row.count; ++j) {
                    auto index = row.first + j;
                    if (!b.grammar.scored && b.grammar.dimensions == 3 && b.third[index] == 0) {
                        continue;
                    }
                    joints.push_back({document.skeleton->points()[j].id, p.points[index]});
                }
                if (!joints.empty()) {
                    add(*id.joints, std::move(joints));
                }
            }
        }
    }
    return out;
}

} // namespace didpix::fmt::yolo
