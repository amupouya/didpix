#include <didpix/apps/review/rank.hpp>
#include <algorithm>
#include <cmath>
#include <tuple>

namespace didpix::apps::review {

namespace {

// A missing signal has no rank. Partition only this cohort, because
// each signal has its own denominator and may exclude different members.
void percentiles(std::span<size_t> indices, std::span<Score> scores, size_t k) {
    auto present = [&](size_t i) { return scores[i].raw[k].has_value(); };
    auto end = std::partition(indices.begin(), indices.end(), present);
    auto active = indices.first(static_cast<size_t>(end - indices.begin()));
    auto value = [&](size_t i) { return *scores[i].raw[k]; };
    if (!std::ranges::is_sorted(active, {}, value)) {
        std::ranges::sort(active, {}, value);
    }
    for (size_t i = 0; i < active.size();) {
        size_t j = i + 1;
        while (j < active.size() && value(active[i]) == value(active[j])) {
            ++j;
        }
        const double p =
            active.size() == 1 ? .5 : (double(i) + double(j - 1)) / (2. * (active.size() - 1));
        while (i < j) {
            scores[active[i++]].percentile[k] = p;
        }
    }
}

// Group once for all signals. The per-signal sorts move only indices
// inside the current cohort, leaving canonical output positions intact.
void rank_cohorts(std::span<const Member> members, std::span<Score> scores, std::span<size_t> index,
                  const data::Limits &limits) {
    auto cohort = [&](size_t i) {
        const auto &s = members[i].sample;
        return std::pair{s.category, s.source};
    };
    if (!std::ranges::is_sorted(index, {}, cohort)) {
        std::ranges::sort(index, {}, cohort);
    }
    while (!index.empty()) {
        const auto key = cohort(index.front());
        size_t count = 1;
        while (count < index.size() && cohort(index[count]) == key) {
            ++count;
        }
        for (size_t k = 0; k < Signals{}.size(); ++k) {
            limits.check();
            percentiles(index.first(count), scores, k);
        }
        index = index.subspan(count);
    }
}

} // namespace

std::vector<Score> rank(const Scope &scope, std::span<const Evidence> evidence, Scoring scoring,
                        data::Limits limits) {
    auto members = scope.members();
    limits.check(members.size());
    limits.check(evidence.size());
    limits.emit(members.size());
    double total = 0;
    for (double weight : scoring.weights) {
        if (weight < 0 || !std::isfinite(weight)) {
            throw std::invalid_argument("Invalid review weight");
        }
        total += weight;
    }
    if (!(total > 0) || !std::isfinite(total)) {
        throw std::invalid_argument("Invalid total weight");
    }
    size_t bytes = 0;
    limits.charge(bytes, members.size(), sizeof(Score) + sizeof(size_t) + 1);
    std::vector<Score> scores(members.size());
    if (evidence.empty()) {
        return scores;
    }
    std::vector<bool> seen(members.size());
    std::vector<size_t> index;
    index.reserve(std::min(scope.eligible(), evidence.size()));
    // Dense evidence often follows the canonical scope. An exact identity
    // check (including revision) replaces a binary search in that case.
    size_t position = 0;
    for (auto &row : evidence) {
        limits.check();
        const auto i = position < members.size() && members[position].sample.ref == row.ref
                           ? position
                           : scope.index(row.ref);
        position = i + 1;
        if (seen[i]) {
            throw std::invalid_argument("Repeated score evidence");
        }
        seen[i] = true;
        for (auto v : row.values) {
            if (v && !(*v >= 0 && *v <= 1)) {
                throw std::invalid_argument("Risk signal outside [0,1]");
            }
        }
        if (members[i].exclusion == Exclusion::none) {
            scores[i].raw = row.values;
            index.push_back(i);
        }
    }
    rank_cohorts(members, scores, index, limits);
    for (auto &s : scores) {
        double sum = 0, weight = 0;
        for (size_t k = 0; k < 3; ++k) {
            if (s.percentile[k]) {
                sum += scoring.weights[k] * *s.percentile[k];
                weight += scoring.weights[k];
            }
        }
        if (weight > 0) {
            s.priority = sum / weight;
        }
    }
    return scores;
}

} // namespace didpix::apps::review
