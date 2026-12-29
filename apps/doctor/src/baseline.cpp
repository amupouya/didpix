#include <didpix/apps/doctor/baseline.hpp>
#include <algorithm>
#include <numeric>
#include <tuple>

namespace didpix::apps::doctor {
namespace {

// Stable IDs survive edits. Preserve version counters in the original findings.
auto key(const Finding &item) {
    auto where = item.where;
    if (where.sample) {
        where.sample->revision = 0;
    }
    if (where.peer) {
        where.peer->revision = 0;
    }
    if (where.object) {
        where.object->object.version = 0;
    }
    return std::tuple{item.check, item.rule, where};
}

std::vector<std::size_t> order(std::span<const Finding> rows) {
    std::vector<std::size_t> result(rows.size());
    std::iota(result.begin(), result.end(), 0);
    std::ranges::sort(result, {}, [&](auto i) { return std::tuple{key(rows[i]), i}; });
    return result;
}
} // namespace

Comparison compare(const Report &before, const Report &after, data::Limits limits) {
    if (before.version().id != after.version().id || before.scope() != after.scope() ||
        before.policy() != after.policy() || before.checks() != after.checks()) {
        throw std::invalid_argument("Incompatible Doctor reports");
    }
    auto a = before.findings(), b = after.findings();
    std::size_t bytes = 0;
    limits.check(a.size());
    limits.check(b.size());
    limits.charge(bytes, a.size(), sizeof(std::size_t));
    limits.charge(bytes, b.size(), sizeof(std::size_t));
    auto left = order(a), right = order(b);
    Comparison result;
    result.complete = before.complete() && after.complete();
    std::size_t i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        limits.emit(result.rows.size() + 1);
        limits.charge(bytes, 1, sizeof(Delta));
        if (j == b.size() || (i < a.size() && key(a[left[i]]) < key(b[right[j]]))) {
            result.rows.push_back(
                {after.complete() ? Change::resolved : Change::unknown, left[i++], {}});
        } else if (i == a.size() || key(b[right[j]]) < key(a[left[i]])) {
            if (before.complete() && b[right[j]].severity == Severity::error) {
                ++result.regressions;
            }
            result.rows.push_back(
                {before.complete() ? Change::added : Change::unknown, {}, right[j++]});
        } else {
            result.rows.push_back({Change::known, left[i++], right[j++]});
        }
    }
    return result;
}
} // namespace didpix::apps::doctor
