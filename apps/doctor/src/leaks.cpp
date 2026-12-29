#include <didpix/apps/doctor/leaks.hpp>
#include "inspection.hpp"
#include <algorithm>
#include <numeric>
#include <tuple>

namespace didpix::apps::doctor {
namespace {

// Stable partition witnesses avoid expanding a duplicate group into all pairs.
void witnesses(Report &r, std::span<const Copy> rows, std::span<const std::size_t> group,
               Rule rule) {
    const auto &first = rows[group.front()];
    auto other =
        std::ranges::find_if(group, [&](auto i) { return rows[i].partition != first.partition; });
    if (other == group.end()) {
        return;
    }
    for (auto i : group) {
        const auto &row = rows[i];
        // Missing bytes sort first. Two available payloads are compared in
        // their exact subgroups and must never be reported as uncertain.
        if (rule == Rule::uncertain_link && !row.bytes.empty() &&
            row.partition == first.partition && !rows[*other].bytes.empty()) {
            continue;
        }
        const auto &peer = row.partition == first.partition ? rows[*other] : first;
        r.add(rule, {row.sample, row.partition, peer.partition, {}, peer.sample});
    }
}
} // namespace

void copies(Report &r, std::span<const Copy> rows) {
    Inspection check_run(r, Check::copies, rows.size());
    std::size_t bytes = 0;
    r.limits().charge(bytes, rows.size(), sizeof(std::size_t));
    std::vector<std::size_t> order(rows.size());
    std::iota(order.begin(), order.end(), 0);
    for (const auto &row : rows) {
        r.require(row.sample);
        if (row.signature.algorithm != rows.front().signature.algorithm ||
            row.signature.profile != rows.front().signature.profile) {
            throw std::invalid_argument("Incompatible duplicate profiles");
        }
    }
    // Read content only within a hash bucket. Ordering by bytes separates
    // collisions, including a third file different from two identical ones.
    std::ranges::sort(order, [&](auto i, auto j) {
        const auto &a = rows[i], &b = rows[j];
        if (a.signature.value != b.signature.value) {
            return a.signature.value < b.signature.value;
        }
        if (a.bytes.size() != b.bytes.size()) {
            return a.bytes.size() < b.bytes.size();
        }
        auto cmp = std::lexicographical_compare_three_way(a.bytes.begin(), a.bytes.end(),
                                                          b.bytes.begin(), b.bytes.end());
        if (cmp != 0) {
            return cmp < 0;
        }
        return std::tie(a.partition, a.sample) < std::tie(b.partition, b.sample);
    });
    for (std::size_t i = 0; i < order.size();) {
        r.limits().check();
        auto first = i++;
        while (i < order.size() &&
               rows[order[first]].signature.value == rows[order[i]].signature.value) {
            ++i;
        }
        auto bucket = std::span(order).subspan(first, i - first);
        if (rows[bucket.front()].bytes.empty()) {
            witnesses(r, rows, bucket, Rule::uncertain_link);
        }
        for (std::size_t j = 0; j < bucket.size();) {
            auto start = j++;
            const auto payload = rows[bucket[start]].bytes;
            while (j < bucket.size() && std::ranges::equal(payload, rows[bucket[j]].bytes)) {
                ++j;
            }
            if (!payload.empty() && j - start > 1) {
                witnesses(r, rows, bucket.subspan(start, j - start), Rule::exact_copy);
            }
        }
    }
}

void leaks(Report &r, const data::Split &split) {
    const auto &audit = split.report();
    const auto units = split.components().units();
    Inspection check_run(r, Check::leaks, units.size());
    for (const auto &u : units) {
        r.require(u.member);
    }
    if (!audit.complete || audit.violations != audit.issues.size()) {
        r.incomplete();
    }
    for (const auto &issue : audit.issues) {
        using enum data::Violation;
        const auto kind = issue.kind;
        Location where{
            issue.member, static_cast<data::Id>(kind), issue.partition, {}, issue.witness};
        if (kind == quota) {
            where.sample.reset();
            where.subject = issue.label;
        }
        if (kind == overlap || kind == chronology) {
            r.add(Rule::split_leak, where);
        } else if (kind == unknown_origin || kind == unknown_time) {
            r.add(Rule::uncertain_link, where);
        } else {
            r.add(Rule::split_constraint, where);
        }
    }
}
} // namespace didpix::apps::doctor
