#include <didpix/apps/splitter/report.hpp>
#include <algorithm>

namespace didpix::apps::splitter {
namespace {
struct Endpoint {
    const data::Membership *fact;
    data::Id partition;
};

// Carry just one anchor for all evidence and one for confirmed evidence.
// Prefer the confirmed witness when a group has both kinds of overlap.
void inspect(Report &report, const Allocation &allocation, std::span<const data::Membership> facts,
             size_t examples, const data::Limits &limits, size_t &used) {
    std::optional<Endpoint> any, confirmed;
    std::optional<Overlap> witness;
    auto group = facts.front().group;
    bool selected = std::ranges::binary_search(allocation.groups.hard, group.kind);
    for (auto &fact : facts) {
        limits.check();
        auto &rows = allocation.rows;
        auto it = std::ranges::lower_bound(rows, fact.member, {}, &data::Assignment::member);
        if (it == rows.end() || it->member != fact.member) {
            throw std::invalid_argument("Stale group member");
        }
        if (!it->assigned) {
            continue;
        }
        auto partition = *it->assigned;
        auto observe = [&](std::optional<Endpoint> &anchor, bool certain) {
            if (!anchor) {
                anchor = Endpoint{&fact, partition};
            } else if (anchor->partition != partition && (!witness || certain)) {
                witness = Overlap{group,
                                  anchor->fact->member,
                                  fact.member,
                                  anchor->partition,
                                  partition,
                                  anchor->fact->evidence,
                                  fact.evidence,
                                  certain,
                                  selected && certain};
            }
        };
        observe(any, false);
        if (fact.confirmed) {
            observe(confirmed, true);
        }
        if (witness && witness->confirmed) {
            break;
        }
    }
    if (!witness) {
        return;
    }
    ++report.overlaps;
    report.confirmed += witness->confirmed;
    report.hard += witness->hard;
    if (report.examples.size() < examples) {
        limits.charge(used, 1, sizeof(Overlap));
        report.examples.push_back(*witness);
    }
}

} // namespace

Report report(const Allocation &allocation, size_t examples, data::Limits limits) {
    auto &check = allocation.check.report();
    limits.check(allocation.rows.size());
    limits.check(allocation.groups.facts.size());
    limits.emit(check.counts.size());
    limits.emit(check.totals.size());
    size_t used = 0;
    limits.charge(used, check.counts.size(), sizeof(Share));
    limits.charge(used, check.totals.size(), sizeof(ClassShare));
    Report result{allocation.status};
    result.changed = check.changed.size();
    for (const auto &row : allocation.rows) {
        limits.check();
        result.excluded += row.excluded && !row.assigned;
        result.unassigned += !row.excluded && !row.assigned;
    }
    result.eligible = allocation.rows.size() - result.excluded;
    for (const auto &unit : check.units) {
        result.indivisible += unit.size > 1;
        result.forced += unit.forced.has_value();
        result.blocked += unit.size && unit.blocked;
    }
    result.partitions.reserve(check.counts.size());
    for (size_t i = 0; i < check.counts.size(); ++i) {
        const auto count = check.counts[i].assigned;
        result.partitions.push_back(
            {allocation.desired.at(i), count,
             result.eligible ? double(count) / double(result.eligible) : 0.0});
    }
    result.classes.reserve(check.totals.size());
    for (auto t : check.totals) {
        if (t.count) {
            result.classes.push_back({t.partition, t.label, t.count, 0, 0});
        }
    }
    std::ranges::sort(result.classes, {}, [](auto c) { return std::pair(c.label, c.partition); });
    for (size_t first = 0; first < result.classes.size();) {
        limits.check();
        size_t last = first;
        data::Id total = 0;
        while (last < result.classes.size() &&
               result.classes[first].label == result.classes[last].label) {
            auto n = result.classes[last++].count;
            if (n > UINT64_MAX - total) {
                throw std::overflow_error("Class report overflow");
            }
            total += n;
        }
        for (; first < last; ++first) {
            auto &cell = result.classes[first];
            cell.total = total;
            cell.actual = double(cell.count) / double(total);
        }
    }

    auto facts = std::span(allocation.groups.facts);
    while (!facts.empty()) {
        auto group = facts.front().group;
        auto end = std::ranges::find_if(facts, [&](auto &f) { return f.group != group; });
        auto count = size_t(end - facts.begin());
        inspect(result, allocation, facts.first(count), std::min(examples, limits.output), limits,
                used);
        facts = facts.subspan(count);
    }
    limits.check();
    return result;
}
} // namespace didpix::apps::splitter
