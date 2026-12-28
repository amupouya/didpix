#include <didpix/ann/schema.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::ann {

namespace {

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Schema preview cancelled");
    }
}

bool narrows(const Field &old, const Field &next) {
    if (!old.allowed.empty()) {
        if ((next.low && old.allowed.front() < *next.low) ||
            (next.high && old.allowed.back() > *next.high)) {
            return true;
        }
        return !next.allowed.empty() && !std::ranges::includes(next.allowed, old.allowed);
    }
    return !next.allowed.empty() || (next.low && (!old.low || *old.low < *next.low)) ||
           (next.high && (!old.high || *old.high > *next.high));
}

// Both vocabularies have already been validated and ordered by field ID.
void compare_fields(const Attributes &old, const Attributes &next, ClassMap link,
                    std::vector<FieldConflict> &out, std::size_t limit,
                    const std::stop_token &stop) {
    auto add = [&](FieldId id, FieldRisk reason) {
        if (out.size() == limit) {
            throw std::length_error("Field conflict limit exceeded");
        }
        out.push_back({link, id, reason});
    };
    auto a = old.fields(), b = next.fields();
    while (!a.empty() || !b.empty()) {
        checkpoint(stop);
        if (b.empty() || (!a.empty() && a.front().id < b.front().id)) {
            add(a.front().id, FieldRisk::removed);
            a = a.subspan(1);
            continue;
        }
        if (a.empty() || b.front().id < a.front().id) {
            if (b.front().required) {
                add(b.front().id, FieldRisk::required);
            }
            b = b.subspan(1);
            continue;
        }

        const auto &x = a.front(), &y = b.front();
        if (!x.required && y.required) {
            add(x.id, FieldRisk::required);
        }
        if (y.min_count > x.min_count || y.max_count < x.max_count) {
            add(x.id, FieldRisk::count);
        }
        if (x.type != y.type) {
            add(x.id, FieldRisk::type);
        } else if (narrows(x, y)) {
            add(x.id, FieldRisk::values);
        }
        a = a.subspan(1);
        b = b.subspan(1);
    }
}

// Group links by source. A source may split, but retirement and reassignment
// cannot both describe the same class.
std::vector<ClassMap> ordered_links(const Schema &from, const Schema &to,
                                    std::span<const ClassMap> mappings,
                                    const std::stop_token &stop) {
    std::vector<ClassMap> links(mappings.begin(), mappings.end());
    std::ranges::sort(links);
    for (std::size_t i = 0; i < links.size(); ++i) {
        checkpoint(stop);
        const auto &m = links[i];
        if (!from.find(m.source) || (m.target && !to.find(*m.target))) {
            throw std::invalid_argument("Unknown class mapping endpoint");
        }
        if (i && links[i - 1].source == m.source && (!links[i - 1].target || links[i - 1] == m)) {
            throw std::invalid_argument("Contradictory or duplicate class mapping");
        }
    }
    return links;
}

} // namespace

Migration preview(const Schema &from, const Schema &to, std::span<const ClassMap> mappings,
                  std::size_t max_changes, std::size_t max_conflicts, const std::stop_token &stop) {
    checkpoint(stop);
    if (from.version() == to.version()) {
        throw std::invalid_argument("Expected distinct schema versions");
    }
    if (mappings.size() > max_changes || from.classes().size() > max_changes) {
        throw std::length_error("Class change limit exceeded");
    }
    Migration result{from.version(), to.version(), from.count(), to.count(), {}, {}, {}};
    const auto links = ordered_links(from, to, mappings, stop);
    for (const auto &c : to.classes()) {
        checkpoint(stop);
        if (!from.find(c.id)) {
            if (result.added.size() == max_changes) {
                throw std::length_error("Class change limit exceeded");
            }
            result.added.push_back(c.id);
        }
    }
    // Count actual incoming links, including implicit same-ID mappings.
    std::vector<ClassId> targets;
    auto it = links.begin();
    for (const auto &c : from.classes()) {
        checkpoint(stop);
        auto begin = it;
        while (it != links.end() && it->source == c.id) {
            ++it;
        }
        auto emit = [&](ClassMap link, Mapping kind) {
            if (result.changes.size() == max_changes - result.added.size()) {
                throw std::length_error("Class change limit exceeded");
            }
            ClassChange change{link, kind};
            if (link.target) {
                const auto &dest = *to.find(*link.target);
                targets.push_back(dest.id);
                change.renamed = c.name != dest.name;
                change.hierarchy = c.parent != dest.parent;
                change.parts = c.required_parts != dest.required_parts;
                change.skeleton = c.skeleton != dest.skeleton;
                compare_fields(c.attributes, dest.attributes, link, result.conflicts, max_conflicts,
                               stop);
            }
            result.changes.push_back(change);
        };
        if (begin == it) {
            if (to.find(c.id)) {
                emit({c.id, c.id}, Mapping::mapped);
            } else {
                emit({c.id, {}}, Mapping::unresolved);
            }
        } else if (!begin->target) {
            emit(*begin, Mapping::retired);
        } else {
            const auto kind = it - begin > 1 ? Mapping::split : Mapping::mapped;
            for (auto p = begin; p != it; ++p) {
                checkpoint(stop);
                emit(*p, kind);
            }
        }
    }
    std::ranges::sort(targets);
    for (auto &change : result.changes) {
        checkpoint(stop);
        if (change.link.target) {
            change.merged = std::ranges::equal_range(targets, *change.link.target).size() > 1;
        }
    }
    return result;
}

} // namespace didpix::ann
