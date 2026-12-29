#include <didpix/ann/policy.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace didpix::ann {

namespace {

void check(std::optional<double> visibility, std::optional<double> size,
           std::optional<double> overlap) {
    for (auto x : {visibility, overlap}) {
        if (x && !(*x >= 0 && *x <= 1)) {
            throw std::invalid_argument("Invalid fraction");
        }
    }
    if (size && (!std::isfinite(*size) || *size < 0)) {
        throw std::invalid_argument("Invalid size");
    }
}

} // namespace

Policy::Policy(std::uint64_t version, const Schema &schema, std::vector<Rule> rules)
    : version_(version), schema_(schema.version()) {
    std::ranges::sort(rules, {}, &Rule::label);
    if (std::ranges::adjacent_find(rules, {}, &Rule::label) != rules.end()) {
        throw std::invalid_argument("Duplicate rule");
    }
    rules_.reserve(rules.size());
    for (auto &rule : rules) {
        const auto *c = schema.find(rule.label);
        if (!c || rule.failure == Action::keep || rule.failure > Action::review) {
            throw std::invalid_argument("Invalid rule");
        }
        check(rule.min_visibility, rule.min_size, rule.max_overlap);
        std::ranges::sort(rule.companions);
        if (std::ranges::adjacent_find(rule.companions) != rule.companions.end()) {
            throw std::invalid_argument("Duplicate companion");
        }
        for (auto id : rule.companions) {
            if (!schema.find(id)) {
                throw std::invalid_argument("Unknown companion");
            }
        }
        Prepared p{std::move(rule), {}};
        if (p.rule.require_parts) {
            p.parts = c->required_parts;
        }
        rules_.push_back(std::move(p));
    }
}

Decision Policy::decide(const Measurement &m) const {
    check(m.visibility, m.size, m.overlap);
    auto p = std::ranges::lower_bound(rules_, m.label, {},
                                      [](const Prepared &r) { return r.rule.label; });

    // A missing measurement must trigger review before any threshold can reject the object.
    // Equality at a configured limit is accepted.
    const Decision unknown{m.object, m.label, Action::review, Reason::missing};
    if (p == rules_.end() || p->rule.label != m.label) {
        return unknown;
    }
    const auto &r = p->rule;
    if ((r.min_visibility && !m.visibility) || (r.min_size && !m.size) ||
        (r.max_overlap && !m.overlap) || (!p->parts.empty() && !m.parts) ||
        (!r.companions.empty() && !m.neighbors)) {
        return unknown;
    }
    if (r.min_visibility && *m.visibility < *r.min_visibility) {
        return {m.object, m.label, r.failure, Reason::visibility};
    }
    if (r.min_size && *m.size < *r.min_size) {
        return {m.object, m.label, r.failure, Reason::size};
    }
    if (r.max_overlap && *m.overlap > *r.max_overlap) {
        return {m.object, m.label, r.failure, Reason::overlap};
    }
    auto absent = [](const auto &required, const auto &present) -> std::optional<ClassId> {
        if (required.empty()) {
            return {};
        }
        if (!std::ranges::is_sorted(*present)) {
            throw std::invalid_argument("Expected sorted evidence");
        }
        auto it = present->begin();
        for (auto id : required) {
            while (it != present->end() && *it < id) {
                ++it;
            }
            if (it == present->end() || *it != id) {
                return id;
            }
        }
        return {};
    };
    if (auto id = absent(p->parts, m.parts)) {
        return {m.object, m.label, r.failure, Reason::part, id};
    }
    if (auto id = absent(r.companions, m.neighbors)) {
        return {m.object, m.label, r.failure, Reason::cooccurrence, id};
    }
    return {m.object, m.label, Action::keep, Reason::passed};
}

std::vector<Decision> Policy::evaluate(SchemaVersion version, std::span<const Measurement> input,
                                       std::size_t max_rows, const std::stop_token &stop) const {
    if (version != schema_) {
        throw std::invalid_argument("Stale policy schema");
    }
    if (input.size() > max_rows) {
        throw std::length_error("Policy output limit exceeded");
    }
    std::vector<Decision> out;
    out.reserve(input.size());
    for (const auto &m : input) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Policy evaluation cancelled");
        }
        out.push_back(decide(m));
    }
    return out;
}

std::vector<LandmarkId> mirror(const Skeleton &skeleton, std::span<const LandmarkId> ids) {
    std::vector<LandmarkId> out;
    out.reserve(ids.size());
    for (auto id : ids) {
        auto i = skeleton.index(id);
        if (!i) {
            throw std::invalid_argument("Unknown landmark");
        }
        out.push_back(skeleton.points()[skeleton.flip()[*i]].id);
    }
    return out;
}

} // namespace didpix::ann
