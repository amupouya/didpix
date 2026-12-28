#include <didpix/data/split.hpp>
#include <algorithm>
#include <tuple>

namespace didpix::data {

namespace {

void require(bool ok) {
    if (!ok) {
        throw std::invalid_argument("Invalid split evidence");
    }
}

template <class T, class K, class F> auto locate(const T &xs, K key, F field) {
    auto it = std::ranges::lower_bound(xs, key, {}, field);
    require(it != xs.end() && (*it).*field == key);
    return it;
}

} // namespace

Split::Split(std::span<const Assignment> input, std::span<const Membership> facts,
             const Lineage *graph, Rules rules, Limits l)
    : units_({}, {}, {}) {
    l.check(input.size());
    l.check(facts.size());
    std::size_t bytes = 0;
    l.charge(bytes, input.size(),
             sizeof(Assignment) + sizeof(Membership) + sizeof(Destination) + sizeof(Ref) * 5 +
                 sizeof(std::size_t) * 3);
    l.charge(bytes, facts.size(), sizeof(Membership));
    l.charge(bytes, rules.partitions.size(), sizeof(Partition) + sizeof(Count));
    l.charge(bytes, rules.banned.size(), sizeof(std::pair<Ref, Id>));
    l.charge(bytes, rules.support.size(), sizeof(Total));
    partitions_.assign(rules.partitions.begin(), rules.partitions.end());
    std::ranges::sort(partitions_, {}, &Partition::id);
    require(std::ranges::adjacent_find(partitions_, {}, &Partition::id) == partitions_.end());
    auto part = [&](Id id) { return locate(partitions_, id, &Partition::id); };
    for (auto p : partitions_) {
        report_.counts.push_back({p.id, 0, p.capacity});
    }
    auto issue = [&](Violation why, Ref x, std::optional<Ref> witness = {},
                     std::optional<Id> p = {}, std::optional<Id> label = {}) {
        ++report_.violations;
        if (report_.issues.size() < l.output) {
            l.charge(bytes, 1, sizeof(Conflict));
            report_.issues.push_back({why, x, witness, p, label});
        }
        if (why == Violation::unknown_origin || why == Violation::unknown_time) {
            report_.complete = false;
        }
    };
    std::vector<Assignment> rows(input.begin(), input.end());
    std::ranges::sort(rows, {}, &Assignment::member);
    std::vector<Ref> keys;
    keys.reserve(rows.size());
    std::vector<Membership> combined(facts.begin(), facts.end());
    for (auto &f : facts) {
        require(f.group.kind != Relation::ancestry);
    }
    bool ancestry = std::ranges::find(rules.hard, Relation::ancestry) != rules.hard.end();
    std::vector<Lineage::Family> families;
    if (ancestry && graph) {
        l.charge(bytes, graph->nodes().size(), sizeof(Lineage::Family));
        auto local = l;
        local.output = Limits::unlimited;
        families = graph->families(local);
    }
    std::vector<Ref> unresolved;
    for (auto &r : rows) {
        l.check();
        auto m = r.member;
        if (r.excluded) {
            excluded_.push_back(m);
        }
        keys.push_back(m);
        if (r.previous) {
            part(*r.previous);
        }
        if (r.interval) {
            require(r.interval->begin < r.interval->end);
        }
        if (r.assigned) {
            auto p = part(*r.assigned);
            auto &count = report_.counts[p - partitions_.begin()];
            if (++count.assigned > p->capacity) {
                issue(Violation::capacity, m, {}, p->id);
            } else {
                --count.remaining;
            }
            if (r.excluded) {
                issue(Violation::excluded, m, {}, p->id);
            }
        } else if (!r.excluded) {
            issue(Violation::unassigned, m);
        }
        if (r.previous != r.assigned) {
            report_.changed.push_back(m);
            if (r.fixed) {
                issue(Violation::fixed, m, {}, r.previous);
            }
            if ((r.previous && part(*r.previous)->closed) ||
                (r.assigned && part(*r.assigned)->closed)) {
                issue(Violation::closed, m, {}, r.assigned);
            }
        }
        if (ancestry) {
            auto n = graph ? graph->find(m) : nullptr;
            if (n) {
                auto family = families[n - graph->nodes().data()];
                auto id = static_cast<Id>(graph->find(family.leader) - graph->nodes().data());
                combined.push_back({{Relation::ancestry, 0, id}, m, id});
                if (!family.unresolved) {
                    continue;
                }
            }
            issue(Violation::unknown_origin, m);
            unresolved.push_back(m);
        }
    }
    auto local = l;
    local.bytes -= bytes;
    local.rows = Limits::unlimited;
    units_ = Components(keys, combined, rules.hard, local);
    for (auto &f : rules.banned) {
        part(f.partition);
        blocked_.emplace_back(units_.leader(f.member), f.partition);
    }
    std::ranges::sort(blocked_);
    for (auto &r : rows) {
        if (r.assigned &&
            std::ranges::binary_search(blocked_, std::pair(units_.leader(r.member), *r.assigned))) {
            issue(Violation::forbidden, r.member, {}, r.assigned);
        }
    }
    auto unit = [&](auto &r) { return std::pair(units_.leader(r.member), r.member); };
    std::vector<std::pair<Ref, std::size_t>> order;
    order.reserve(rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        order.emplace_back(unit(rows[i]).first, i);
    }
    std::ranges::sort(order);
    for (std::size_t i = 0; i < order.size();) {
        l.check();
        auto leader = order[i].first;
        Destination d{leader, {}, false, 0};
        const Assignment *fixed = nullptr, *placed = nullptr;
        std::size_t closed = 0;
        while (i < order.size() && order[i].first == leader) {
            auto &r = rows[order[i++].second];
            if (r.excluded) {
                continue;
            }
            ++d.size;
            if (std::ranges::binary_search(unresolved, r.member)) {
                d.blocked = true;
            }
            bool frozen = r.previous && part(*r.previous)->closed;
            if (frozen) {
                ++closed;
            }
            if (frozen || r.fixed) {
                if (!r.previous) {
                    d.blocked = true;
                }
                if (fixed && fixed->previous != r.previous) {
                    d.blocked = true;
                    issue(Violation::lock_conflict, r.member, fixed->member, r.previous);
                } else {
                    fixed = &r;
                    d.forced = r.previous;
                }
            }
            if (r.assigned) {
                if (placed && placed->assigned != r.assigned) {
                    issue(Violation::overlap, r.member, placed->member, r.assigned);
                } else {
                    placed = &r;
                }
            }
        }
        if (!d.size) {
            d.blocked = true;
        }
        if (closed && closed != d.size) {
            d.blocked = true;
            issue(Violation::lock_conflict, leader, fixed->member, d.forced);
        } else if (closed && d.forced) {
            grandfathered_.emplace_back(leader, *d.forced);
        }
        if (d.forced && std::ranges::binary_search(blocked_, std::pair(leader, *d.forced))) {
            d.blocked = true;
        }
        if (!d.blocked && std::ranges::none_of(partitions_, [&](auto p) {
                return d.size <= p.capacity && (!d.forced || *d.forced == p.id) &&
                       (!p.closed || closed == d.size) &&
                       !std::ranges::binary_search(blocked_, std::pair(leader, p.id));
            })) {
            d.blocked = true;
        }
        if (d.blocked && d.size) {
            issue(Violation::no_destination, leader, {}, d.forced);
        }
        report_.units.push_back(d);
    }
    for (auto &x : rules.support) {
        l.check();
        auto r = locate(rows, x.member, &Assignment::member);
        if (r->assigned) {
            report_.totals.push_back({*r->assigned, x.label, x.count});
        }
    }
    auto key = [](auto &t) { return std::pair(t.partition, t.label); };
    auto &totals = report_.totals;
    std::ranges::sort(totals, {}, key);
    std::size_t used = 0;
    for (auto t : totals) {
        if (used && key(totals[used - 1]) == key(t)) {
            auto &n = totals[used - 1].count;
            if (t.count > UINT64_MAX - n) {
                throw std::overflow_error("Class support");
            }
            n += t.count;
        } else {
            totals[used++] = t;
        }
    }
    totals.resize(used);
    for (auto &q : rules.quotas) {
        part(q.partition);
        require(q.minimum <= q.maximum);
        auto it = std::ranges::lower_bound(totals, key(q), {}, key);
        Id n = it == totals.end() || key(*it) != key(q) ? 0 : it->count;
        if (n < q.minimum || n > q.maximum) {
            issue(Violation::quota, {}, {}, q.partition, q.label);
        }
    }
    if (rules.chronological) {
        std::vector<const Assignment *> timed;
        std::optional<Id> base;
        for (auto &r : rows) {
            if (r.assigned && !r.excluded) {
                if (!r.timebase || !r.interval || (base && r.timebase != base)) {
                    issue(Violation::unknown_time, r.member);
                    continue;
                }
                base = r.timebase;
                timed.push_back(&r);
            }
        }
        auto rank = [&](auto r) { return part(*r->assigned)->order; };
        std::ranges::sort(
            timed, {}, [&](auto r) { return std::tuple(rank(r), r->interval->begin, r->member); });
        const Assignment *previous = nullptr, *maximum = nullptr;
        for (std::size_t i = 0; i < timed.size(); ++i) {
            l.check();
            auto r = timed[i];
            if (i && rank(timed[i - 1]) != rank(r)) {
                previous = maximum;
            }
            if (previous && (previous->interval->end > r->interval->begin ||
                             Id(r->interval->begin) - Id(previous->interval->end) < rules.gap)) {
                issue(Violation::chronology, r->member, previous->member);
            }
            if (!maximum || maximum->interval->end < r->interval->end) {
                maximum = r;
            }
        }
    }
    l.check();
}

bool Split::eligible(Ref member, Id id) const {
    auto k = units_.leader(member);
    auto d = locate(report_.units, k, &Destination::leader);
    auto p = locate(partitions_, id, &Partition::id);
    return !std::ranges::binary_search(excluded_, member) && !d->blocked &&
           d->size <= p->capacity && (!d->forced || d->forced == id) &&
           (!p->closed || std::ranges::binary_search(grandfathered_, std::pair(k, id))) &&
           !std::ranges::binary_search(blocked_, std::pair(k, id));
}

} // namespace didpix::data
