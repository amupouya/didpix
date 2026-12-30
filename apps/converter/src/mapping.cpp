#include <didpix/apps/converter/mapping.hpp>
#include <algorithm>

namespace didpix::apps::converter {

Mapping::Mapping(data::Version revision, std::vector<ann::ClassId> order, data::Limits limits)
    : revision_(revision), classes_(std::move(order), 0, UINT64_MAX, limits) {}

Mapping::Mapping(data::Version revision, std::vector<ann::ClassId> order, const ann::Schema &from,
                 const ann::Schema &to, std::span<const ann::ClassMap> links, data::Limits limits)
    : Mapping(revision, std::move(order), limits) {
    plan_.emplace(from, to, links, classes_, limits);
}

Bindings Mapping::bind(data::Ref sample, data::Version document, std::span<const Label> labels,
                       data::Limits limits) const {
    limits.check(labels.size());
    limits.emit(labels.size());
    size_t used = 0;
    limits.charge(used, labels.size(), sizeof(ann::ObjectKey) + sizeof(Link));
    std::vector<ann::ObjectKey> keys;
    bool ordered = true;
    std::vector<fmt::Assignment> assignments;
    if (plan_) {
        limits.charge(used, labels.size(), sizeof(fmt::Assignment) + sizeof(fmt::ClassBinding));
        assignments.reserve(labels.size());
    }
    for (size_t i = 0; i < labels.size(); ++i) {
        const auto &label = labels[i];
        limits.check();
        if (i && labels[i - 1].object >= label.object) {
            ordered = false;
        }
        if (plan_) {
            assignments.push_back(label.category);
        } else if (label.category.choice) {
            throw std::invalid_argument("Class choice requires a schema mapping");
        }
    }
    if (!ordered) {
        keys.reserve(labels.size());
        for (const auto &label : labels) {
            keys.push_back(label.object);
        }
        std::ranges::sort(keys);
        if (std::ranges::adjacent_find(keys) != keys.end()) {
            throw std::invalid_argument("Duplicate object identity");
        }
    }
    std::vector<fmt::ClassBinding> resolved;
    if (plan_) {
        resolved = plan_->bind(assignments, limits);
    }
    Bindings result;
    result.rows.reserve(labels.size());
    for (size_t i = 0; i < labels.size(); ++i) {
        limits.check();
        const auto &label = labels[i];
        auto source = label.category.source;
        auto target = plan_ ? resolved[i].target : std::optional{source};
        auto index = plan_ ? resolved[i].encoded : classes_.encode(source);
        result.rows.push_back({label.object, source, target, index});
        fmt::Subject who{sample, document, label.object, fmt::Entity::object};
        if (!index) {
            limits.charge(used, 1, sizeof(fmt::Finding));
            result.findings.push_back(
                {{who, "class"}, fmt::Change::unresolved, "No unique destination class", source});
        } else if (plan_ && (resolved[i].merged || resolved[i].mapping == ann::Mapping::split ||
                             source != *target)) {
            limits.charge(used, 1, sizeof(fmt::Finding));
            const bool merge = resolved[i].merged;
            result.findings.push_back(
                {{who, "class"},
                 merge ? fmt::Change::approximated : fmt::Change::reversible,
                 merge ? "Merged destination class" : "Explicit class mapping",
                 source,
                 *target});
        }
    }
    return result;
}
} // namespace didpix::apps::converter
