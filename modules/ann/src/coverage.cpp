#include <didpix/ann/coverage.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::ann {

Eligibility assess(const Coverage &c, const Schema &schema, std::span<const Fact> facts,
                   bool exhaustive, const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Coverage assessment cancelled");
    }
    if (c.state > Examination::negative || c.file > LabelFile::present ||
        (c.scope.time && c.scope.time->begin >= c.scope.time->end)) {
        throw std::invalid_argument("Invalid coverage scope");
    }
    auto classes = c.scope.classes;
    std::ranges::sort(classes);
    if (std::ranges::adjacent_find(classes) != classes.end()) {
        throw std::invalid_argument("Duplicate scope class");
    }
    for (auto id : classes) {
        if (!schema.find(id)) {
            throw std::invalid_argument("Unknown scope class");
        }
    }
    if (c.ignored) {
        return {Exclusion::ignored};
    }
    if (c.state != Examination::negative) {
        return {Exclusion::unconfirmed};
    }
    if (!exhaustive) {
        return {Exclusion::incomplete};
    }
    for (const auto &f : facts) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Coverage assessment cancelled");
        }
        if (f.sample != c.scope.sample || f.overlap == Intersection::none) {
            continue;
        }
        if (!schema.find(f.label) || f.kind > FactKind::uncertain ||
            f.overlap > Intersection::unknown) {
            throw std::invalid_argument("Invalid coverage evidence");
        }
        if (!classes.empty() && !std::ranges::binary_search(classes, f.label)) {
            continue;
        }
        if (f.overlap == Intersection::unknown) {
            return {Exclusion::incomplete, f.object};
        }
        switch (f.kind) {
        case FactKind::positive:
            return {Exclusion::positive, f.object};
        case FactKind::ignore:
            return {Exclusion::ignored, f.object};
        case FactKind::crowd:
            return {Exclusion::crowd, f.object};
        case FactKind::uncertain:
            return {Exclusion::uncertain, f.object};
        }
    }
    return {Exclusion::none};
}

// An empty label list can also mean the sample was never examined. Require explicit evidence
// for the requested scope before recording a negative.
Coverage confirm_negative(const Coverage &coverage, const Schema &schema,
                          std::span<const Fact> facts, bool exhaustive,
                          const std::stop_token &stop) {
    auto result = coverage;
    result.state = Examination::negative;
    if (!assess(result, schema, facts, exhaustive, stop).eligible()) {
        throw std::invalid_argument("Scope cannot be confirmed negative");
    }
    return result;
}

} // namespace didpix::ann
