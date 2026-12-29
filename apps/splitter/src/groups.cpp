#include <didpix/apps/splitter/groups.hpp>
#include <algorithm>
#include <cmath>
#include <tuple>

namespace didpix::apps::splitter {

Groups groups(std::span<const data::Membership> facts, std::span<const data::Relation> hard,
              std::optional<double> similarity, data::Limits limits) {
    using R = data::Relation;
    auto valid = [](double score) { return std::isfinite(score) && score >= 0 && score <= 1; };
    if (similarity && !valid(*similarity)) {
        throw std::invalid_argument("Invalid similarity threshold");
    }
    limits.check(facts.size());
    limits.check(hard.size());
    size_t used = 0;
    limits.charge(used, facts.size(), sizeof(data::Membership));
    limits.charge(used, hard.size(), sizeof(R));
    Groups out;
    out.hard.assign(hard.begin(), hard.end());
    if (similarity) {
        out.hard.push_back(R::duplicate);
    }
    std::ranges::sort(out.hard);
    if (!out.hard.empty() && out.hard.back() > R::ancestry) {
        throw std::invalid_argument("Unknown grouping relation");
    }
    out.hard.erase(std::ranges::unique(out.hard).begin(), out.hard.end());

    // Check contradictory copies before weakening any evidence. Sorting
    // also lets the component builder reuse this order for its witness tree.
    out.facts.assign(facts.begin(), facts.end());
    auto key = [](const data::Membership &f) { return std::tuple(f.group, f.member, f.evidence); };
    std::ranges::sort(out.facts, {}, key);
    for (size_t i = 0; i < out.facts.size(); ++i) {
        limits.check();
        const auto &f = out.facts[i];
        if (f.group.kind >= R::ancestry || (f.confidence && !valid(*f.confidence)) ||
            (i && key(out.facts[i - 1]) == key(f) && out.facts[i - 1] != f)) {
            throw std::invalid_argument("Invalid or contradictory grouping evidence");
        }
    }
    out.facts.erase(std::ranges::unique(out.facts).begin(), out.facts.end());
    limits.emit(out.facts.size());
    if (similarity) {
        for (auto &f : out.facts) {
            if (f.group.kind == R::duplicate && f.confirmed && f.confidence &&
                *f.confidence < *similarity) {
                f.confirmed = false;
                ++out.below;
            }
        }
    }
    return out;
}
} // namespace didpix::apps::splitter
