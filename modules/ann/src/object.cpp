#include <didpix/ann/object.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace didpix::ann {

namespace {

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Object validation cancelled");
    }
}

} // namespace

Object clone(const Object &source, ObjectId id) {
    if (source.key.id == id) {
        throw std::invalid_argument("Clone reuses object ID");
    }
    auto result = source;
    result.key = {id, 0};
    result.source = source.key;
    return result;
}

void validate(const Object &object, const Schema &schema, AttrBudget budget,
              const std::stop_token &stop) {
    checkpoint(stop);
    if (object.schema != schema.version() || object.subject > Subject::region ||
        object.origin > Origin::inferred || object.layer > Layer::reference ||
        (object.source && object.source->id == object.key.id &&
         object.source->version >= object.key.version)) {
        throw std::invalid_argument("Invalid object identity, origin or schema version");
    }
    if (object.labels.size() > schema.count().max) {
        throw std::invalid_argument("Too many labels");
    }
    std::vector<ClassId> labels;
    labels.reserve(object.labels.size());
    for (const auto &label : object.labels) {
        labels.push_back(label.id);
    }
    if (schema.check(labels) != LabelError::none) {
        throw std::invalid_argument("Invalid class assignment");
    }
    std::vector<Assignment> row;
    for (const auto &label : object.labels) {
        checkpoint(stop);
        if (label.confidence && !(0 <= *label.confidence && *label.confidence <= 1)) {
            throw std::invalid_argument("Invalid label confidence");
        }
        if (label.attributes.size() > budget.assignments) {
            throw std::length_error("Object attribute limit exceeded");
        }
        row.clear();
        for (const auto &a : label.attributes) {
            row.push_back({a.field, a.values});
        }
        if (!schema.find(label.id)
                 ->attributes.validate(std::array<AttrRow, 1>{row}, budget, stop)
                 .valid()) {
            throw std::invalid_argument("Invalid object attributes");
        }
    }
}

void validate_relations(std::span<const ObjectId> ids, std::span<const Relation> edges,
                        const std::stop_token &stop) {
    checkpoint(stop);
    std::vector<ObjectId> keys(ids.begin(), ids.end());
    std::ranges::sort(keys);
    if (std::ranges::adjacent_find(keys) != keys.end()) {
        throw std::invalid_argument("Duplicate object ID");
    }
    auto index = [&](ObjectId id) {
        const auto it = std::ranges::lower_bound(keys, id);
        if (it == keys.end() || *it != id) {
            throw std::invalid_argument("Dangling relation");
        }
        return static_cast<std::size_t>(it - keys.begin());
    };
    std::vector<Relation> links(edges.begin(), edges.end());
    std::ranges::sort(links);
    if (std::ranges::adjacent_find(links) != links.end()) {
        throw std::invalid_argument("Duplicate relation");
    }
    // Process only hierarchical edges. One sorted adjacency table avoids
    // allocating a separate edge list for each object.
    std::vector<std::size_t> incoming(keys.size()), ready;
    for (const auto &link : links) {
        checkpoint(stop);
        if (link.from == link.to || link.kind > RelationKind::directed) {
            throw std::invalid_argument("Invalid relation");
        }
        index(link.from);
        const auto dest = index(link.to);
        if (link.kind != RelationKind::directed) {
            ++incoming[dest];
        }
    }
    ready.reserve(keys.size());
    for (std::size_t i = 0; i < keys.size(); ++i) {
        if (!incoming[i]) {
            ready.push_back(i);
        }
    }
    for (std::size_t i = 0; i < ready.size(); ++i) {
        checkpoint(stop);
        for (auto link : std::ranges::equal_range(links, keys[ready[i]], {}, &Relation::from)) {
            if (link.kind == RelationKind::directed) {
                continue;
            }
            const auto dest = index(link.to);
            if (!--incoming[dest]) {
                ready.push_back(dest);
            }
        }
    }
    if (ready.size() != keys.size()) {
        throw std::invalid_argument("Cyclic object hierarchy");
    }
}

} // namespace didpix::ann
