#include <didpix/apps/review/rank.hpp>
#include <algorithm>
#include <cmath>
#include <tuple>

namespace didpix::apps::review {

namespace {

void percentiles(std::span<const Member> members, std::span<Score> scores, size_t k,
                 std::vector<size_t> &index, data::Limits limits) {
    index.clear();
    for (size_t i = 0; i < members.size(); ++i) {
        if (scores[i].raw[k] && members[i].exclusion == Exclusion::none) {
            index.push_back(i);
        }
    }
    auto cohort = [&](size_t i) {
        auto &s = members[i].sample;
        return std::pair{s.category, s.source};
    };
    auto value = [&](size_t i) { return *scores[i].raw[k]; };
    std::ranges::sort(index, {}, [&](size_t i) { return std::pair{cohort(i), value(i)}; });
    for (size_t begin = 0; begin < index.size();) {
        limits.check();
        size_t end = begin + 1;
        while (end < index.size() && cohort(index[begin]) == cohort(index[end])) {
            ++end;
        }
        for (size_t i = begin; i < end;) {
            size_t j = i + 1;
            while (j < end && value(index[i]) == value(index[j])) {
                ++j;
            }
            double p = end - begin == 1
                           ? .5
                           : (double(i - begin) + double(j - 1 - begin)) / (2. * (end - begin - 1));
            while (i < j) {
                scores[index[i++]].percentile[k] = p;
            }
        }
        begin = end;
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
    for (auto &row : evidence) {
        limits.check();
        auto i = scope.index(row.ref);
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
        }
    }
    std::vector<size_t> index;
    index.reserve(scope.eligible());
    for (size_t k = 0; k < 3; ++k) {
        percentiles(members, scores, k, index, limits);
    }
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
