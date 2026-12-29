#include <didpix/apps/annotator/edit.hpp>
#include <didpix/apps/annotator/labels.hpp>
#include <algorithm>
#include <limits>

namespace didpix::apps::annotator {

namespace {

const ann::Record &current(const ann::Document &doc, const Target &t) {
    auto record = doc.find(t.object.id);
    if (!record || record->object.key != t.object || record->object.sample != t.sample) {
        throw ann::Conflict("Stale selection");
    }
    return *record;
}

std::uint64_t next(std::uint64_t v) {
    if (v == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("Revision exhausted");
    }
    return v + 1;
}

ann::Batch bulk(const ann::Document &doc, std::uint64_t head, std::span<const Target> targets,
                std::optional<std::span<const ann::Label>> labels, size_t limit,
                std::stop_token stop) {
    if (head != doc.head()) {
        throw ann::Conflict("Stale bulk action");
    }
    if (targets.empty()) {
        throw std::invalid_argument("Empty selection");
    }
    if (targets.size() > limit) {
        throw std::length_error("Selection exceeds limit");
    }
    ann::Batch batch{head, labels ? "Relabel selection" : "Delete selection"};
    batch.changes.reserve(targets.size());
    for (auto &t : targets) {
        mask::checkpoint(stop);
        auto &record = current(doc, t);
        ann::Change change{t.object.id, t.object.version, {}, !labels, t.overlaps, t.policy};
        if (labels) {
            auto &after = change.replacement.emplace(record);
            after.object.key.version = next(t.object.version);
            after.object.labels.assign(labels->begin(), labels->end());
        }
        batch.changes.push_back(std::move(change));
    }
    return batch;
}

} // namespace

ann::Batch relabel(const ann::Document &doc, std::uint64_t head, std::span<const Target> targets,
                   std::span<const ann::Label> labels, size_t limit, std::stop_token stop) {
    return bulk(doc, head, targets, labels, limit, stop);
}

ann::Batch remove(const ann::Document &doc, std::uint64_t head, std::span<const Target> targets,
                  size_t limit, std::stop_token stop) {
    return bulk(doc, head, targets, {}, limit, stop);
}

ann::Change duplicate(const ann::Document &doc, const Target &t, ann::ObjectId id,
                      std::span<const CopyShape> shapes) {
    auto &original = current(doc, t);
    if (shapes.size() != original.shapes.size()) {
        throw std::invalid_argument("Incomplete duplicate shape mapping");
    }
    ann::Record copy{ann::clone(original.object, id)};
    copy.shapes.reserve(shapes.size());
    for (size_t i = 0; i < shapes.size(); ++i) {
        auto a = original.shapes[i].get();
        if (a.id == shapes[i].id) {
            throw std::invalid_argument("Reused shape identity");
        }
        a.object = copy.object.key;
        a.id = shapes[i].id;
        a.version = 0;
        copy.shapes.emplace_back(std::move(a), shapes[i].source);
    }
    return {id, {}, std::move(copy), false, t.overlaps};
}

ann::Change attach(const ann::Document &doc, const Target &t, ann::ShapeId id,
                   ann::Geometry geometry, const ann::ShapeSource &source) {
    auto record = current(doc, t);
    record.object.key.version = next(t.object.version);
    auto &shapes = record.shapes;
    auto slot = std::ranges::find(shapes, id, [](auto &s) { return s.get().id; });
    auto version = slot == shapes.end() ? 0 : next(slot->get().version);
    ann::BoundShape updated({id, record.object.key, version, source.space, std::move(geometry)},
                            source);
    if (slot == shapes.end()) {
        shapes.push_back(std::move(updated));
    } else {
        *slot = std::move(updated);
    }
    return {t.object.id, t.object.version, std::move(record), false, t.overlaps, t.policy};
}

std::shared_ptr<const ann::Edit> preview(const ann::Document &doc, Gesture g,
                                         std::stop_token stop) {
    if (!g.ink) {
        check_policy(doc, g.batch);
        return std::make_shared<const ann::Edit>(doc.preview(std::move(g.batch), stop));
    }
    auto &ink = *g.ink;
    return paint(doc, std::move(g.batch), ink.owner, ink.path, ink.brush, ink.action, ink.budget,
                 stop);
}

} // namespace didpix::apps::annotator
