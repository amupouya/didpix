#include <didpix/data/group.hpp>
#include <algorithm>
#include <numeric>
#include <cmath>

namespace didpix::data {

namespace {

auto by_group(const Membership &membership) {
    return std::tuple(membership.group, membership.member, membership.evidence);
}

void check_keys(std::span<const Ref> keys) {
    for (std::size_t i = 1; i < keys.size(); ++i) {
        if (keys[i].key.dataset != keys.front().key.dataset || keys[i - 1].key == keys[i].key) {
            throw std::invalid_argument("Mixed datasets or duplicate member");
        }
    }
}

void validate(const Membership &membership) {
    if (membership.group.kind > Relation::ancestry ||
        (membership.confidence && (!std::isfinite(*membership.confidence) ||
                                   *membership.confidence < 0 || *membership.confidence > 1))) {
        throw std::invalid_argument("Invalid group evidence");
    }
}

} // namespace

Groups::Groups(std::span<const Ref> keys, std::span<const Membership> facts, Limits l) {
    l.check(keys.size());
    l.check(facts.size());
    std::size_t bytes = 0;
    l.charge(bytes, keys.size(), sizeof(Ref));
    l.charge(bytes, facts.size(), 2 * sizeof(Membership));
    keys_.assign(keys.begin(), keys.end());
    std::ranges::sort(keys_);
    check_keys(keys_);
    forward_.assign(facts.begin(), facts.end());

    // Keep both directions searchable. A sample may participate in several overlapping groups.
    std::ranges::sort(forward_, {}, by_group);
    const Membership *prev = nullptr;
    for (auto &f : forward_) {
        l.check();
        validate(f);
        if (!std::ranges::binary_search(keys_, f.member)) {
            throw std::invalid_argument("Stale group member");
        }
        if (prev && by_group(*prev) == by_group(f) && *prev != f) {
            throw std::invalid_argument("Contradictory group evidence");
        }
        prev = &f;
    }
    forward_.erase(std::ranges::unique(forward_).begin(), forward_.end());
    reverse_ = forward_;
    std::ranges::sort(reverse_, {},
                      [](auto &m) { return std::tuple(m.member, m.group, m.evidence); });
    l.check();
}

std::span<const Membership> Groups::members(Group g) const & {
    return std::ranges::equal_range(forward_, g, {}, &Membership::group);
}

std::span<const Membership> Groups::groups(Ref k) const & {
    return std::ranges::equal_range(reverse_, k, {}, &Membership::member);
}

std::vector<Ref> Groups::overlap(Group a, Group b, Limits l) const {
    l.check();
    auto x = members(a), y = members(b);
    std::vector<Ref> result;
    std::size_t bytes = 0;
    while (!x.empty() && !y.empty()) {
        l.check();
        auto u = x.front().member, v = y.front().member;
        if (u == v && (result.empty() || result.back() != u)) {
            l.emit(result.size() + 1);
            l.charge(bytes, 1, sizeof(Ref));
            result.push_back(u);
        }
        if (u <= v) {
            x = x.subspan(1);
        }
        if (v <= u) {
            y = y.subspan(1);
        }
    }
    return result;
}

Components Groups::components(std::span<const Relation> hard, Limits l) const {
    return Components(keys_, forward_, hard, l);
}

std::size_t Components::index(Ref k) const {
    auto it = std::ranges::lower_bound(units_, k, {}, &Unit::member);
    if (it == units_.end() || it->member != k) {
        throw std::invalid_argument("Unknown or stale member");
    }
    return it - units_.begin();
}

Ref Components::leader(Ref k) const {
    return units_[index(k)].leader;
}

Components::Components(std::span<const Ref> keys, std::span<const Membership> facts,
                       std::span<const Relation> hard, Limits l) {
    l.check(keys.size());
    l.check(facts.size());
    std::size_t bytes = 0;
    l.charge(bytes, keys.size(), sizeof(Unit) + 3 * sizeof(std::size_t));
    l.charge(bytes, facts.size(), sizeof(Membership));
    units_.reserve(keys.size());
    for (auto k : keys) {
        units_.push_back({k, k});
    }
    std::ranges::sort(units_);
    for (std::size_t i = 1; i < units_.size(); ++i) {
        if (units_[i].member.key.dataset != units_[0].member.key.dataset ||
            units_[i].member.key == units_[i - 1].member.key) {
            throw std::invalid_argument("Duplicate or foreign group key");
        }
    }
    std::vector<std::size_t> parent(keys.size()), sizes(keys.size(), 1), minimum(keys.size());
    std::iota(parent.begin(), parent.end(), 0);
    minimum = parent;
    auto root = [&](std::size_t i) {
        while (i != parent[i]) {
            parent[i] = parent[parent[i]];
            i = parent[i];
        }
        return i;
    };
    std::vector<Membership> ordered;
    if (!std::ranges::is_sorted(facts, {}, by_group)) {
        ordered.assign(facts.begin(), facts.end());
        std::ranges::sort(ordered, {}, by_group);
        facts = ordered;
    }
    const Membership *anchor = nullptr, *prev = nullptr;
    for (auto &m : facts) {
        l.check();
        validate(m);
        auto j = index(m.member);
        if (prev && by_group(*prev) == by_group(m) && *prev != m) {
            throw std::invalid_argument("Contradictory evidence");
        }
        prev = &m;
        if (!m.confirmed || std::ranges::find(hard, m.group.kind) == hard.end()) {
            continue;
        }
        if (!anchor || anchor->group != m.group) {
            anchor = &m;
            continue;
        }
        auto a = root(index(anchor->member)), b = root(j);
        if (a == b) {
            continue;
        }
        if (sizes[a] < sizes[b]) {
            std::swap(a, b);
        }
        parent[b] = a;
        sizes[a] += sizes[b];
        minimum[a] = std::min(minimum[a], minimum[b]);
        l.charge(bytes, 2, sizeof(Link));
        edges_.push_back({anchor->member, m.member, m.group, anchor->evidence, m.evidence});
        edges_.push_back({m.member, anchor->member, m.group, m.evidence, anchor->evidence});
    }
    for (std::size_t i = 0; i < units_.size(); ++i) {
        parent[i] = root(i);
    }
    for (std::size_t i = 0; i < units_.size(); ++i) {
        parent[i] = minimum[parent[i]];
        units_[i].leader = units_[parent[i]].member;
    }
    leaders_ = std::move(parent);
    std::ranges::sort(edges_, {}, [](auto &e) { return std::pair(e.from, e.to); });
    l.check();
}

std::vector<Ref> Components::expand(std::span<const Ref> selected, Limits l) const {
    l.check(selected.size());
    std::size_t bytes = 0;
    l.charge(bytes, units_.size(), 1);
    std::vector<bool> flags(units_.size());
    for (auto x : selected) {
        flags[index(leader(x))] = true;
    }
    std::vector<Ref> result;
    for (std::size_t i = 0; i < units_.size(); ++i) {
        l.check();
        if (flags[leaders_[i]]) {
            l.emit(result.size() + 1);
            l.charge(bytes, 1, sizeof(Ref));
            result.push_back(units_[i].member);
        }
    }
    return result;
}

std::optional<std::vector<Link>> Components::path(Ref from, Ref to, Limits l) const {
    l.check();
    if (leader(from) != leader(to)) {
        return {};
    }
    std::size_t bytes = 0;
    l.charge(bytes, units_.size(), sizeof(Ref) + sizeof(const Link *));
    std::vector<const Link *> prev(units_.size());
    std::vector<Ref> q{from};
    for (std::size_t i = 0; i < q.size() && q[i] != to; ++i) {
        l.check(i + 1);
        for (auto &e : std::ranges::equal_range(edges_, q[i], {}, &Link::from)) {
            auto j = index(e.to);
            if (e.to == from || prev[j]) {
                continue;
            }
            prev[j] = &e;
            q.push_back(e.to);
        }
    }
    std::vector<Link> result;
    while (to != from) {
        l.emit(result.size() + 1);
        l.charge(bytes, 1, sizeof(Link));
        auto e = prev[index(to)];
        result.push_back(*e);
        to = e->from;
    }
    std::ranges::reverse(result);
    return result;
}

} // namespace didpix::data
