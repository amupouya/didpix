#include <didpix/fmt/loss.hpp>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <map>

namespace didpix::fmt {

namespace {

// Order positions by qualified field identity. Input order can change across formats without
// implying a change in value.
std::vector<size_t> index(std::span<const Fact> values, const data::Limits &limits) {
    std::vector<size_t> out(values.size());
    std::iota(out.begin(), out.end(), size_t{0});
    for (auto &f : values) {
        limits.check();
        auto p = std::get_if<double>(&f.value);
        if (f.field.path.empty() || f.field.subject.kind > Entity::other ||
            (p && !std::isfinite(*p)) || (f.continuous && (!p || f.units.empty()))) {
            throw std::invalid_argument("Invalid comparison fact");
        }
    }
    auto key = [&](size_t i) -> const FieldKey & { return values[i].field; };
    std::ranges::sort(out, {}, key);
    if (std::ranges::adjacent_find(out, {}, key) != out.end()) {
        throw std::invalid_argument("Duplicate comparison key");
    }
    return out;
}

} // namespace

Comparison compare(std::span<const Fact> before, std::span<const Fact> after,
                   std::span<const Tolerance> tolerances, size_t examples, data::Limits limits) {
    limits.check(before.size());
    limits.check(after.size());
    limits.check(tolerances.size());
    size_t used = 0;
    limits.charge(used, before.size(), sizeof(size_t));
    limits.charge(used, after.size(), sizeof(size_t));
    std::map<std::string_view, double> thresholds;
    for (auto t : tolerances) {
        if (t.units.empty() || !std::isfinite(t.absolute) || t.absolute < 0 ||
            !thresholds.emplace(t.units, t.absolute).second) {
            throw std::invalid_argument("Invalid tolerance");
        }
    }
    auto left = index(before, limits), right = index(after, limits);
    Comparison out;
    std::map<std::string_view, size_t> maxima;
    auto witness = [&](const FieldKey &key) {
        if (out.examples.size() >= std::min(examples, limits.output)) {
            return;
        }
        limits.charge(used, 1, sizeof(FieldKey));
        limits.charge(used, key.path.size(), 1);
        out.examples.push_back(key);
    };
    size_t i = 0, j = 0;
    while (i < left.size() || j < right.size()) {
        limits.check();
        if (j == right.size() ||
            (i < left.size() && before[left[i]].field < after[right[j]].field)) {
            ++out.missing;
            witness(before[left[i++]].field);
            continue;
        }
        if (i == left.size() || after[right[j]].field < before[left[i]].field) {
            ++out.extra;
            witness(after[right[j++]].field);
            continue;
        }
        auto row = left[i++];
        auto &a = before[row];
        auto &b = after[right[j++]];
        ++out.matched;
        if (a.units != b.units || a.continuous != b.continuous ||
            a.value == Value(Presence::unknown) || b.value == Value(Presence::unknown)) {
            ++out.incomparable;
            witness(a.field);
            continue;
        }
        if (a.value == b.value) {
            continue;
        }
        ++out.changed;
        witness(a.field);
        if (!a.continuous) {
            continue;
        }
        auto delta = std::abs(std::get<double>(a.value) - std::get<double>(b.value));
        if (!std::isfinite(delta)) {
            throw std::range_error("Coordinate drift overflow");
        }
        auto threshold = thresholds.find(a.units);
        if (threshold != thresholds.end() && delta <= threshold->second) {
            ++out.within;
        }
        auto [it, inserted] = maxima.emplace(a.units, out.drift.size());
        if (inserted) {
            limits.charge(used, 1, sizeof(Comparison::Drift));
            limits.charge(used, a.units.size(), 1);
            out.drift.push_back({a.units, delta, row});
        } else if (auto &max = out.drift[it->second]; delta > max.maximum) {
            max.maximum = delta;
            max.index = row;
        }
    }
    return out;
}

} // namespace didpix::fmt
