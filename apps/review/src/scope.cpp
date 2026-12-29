#include <didpix/apps/review/scope.hpp>
#include <algorithm>

namespace didpix::apps::review {

namespace {
Exclusion exclude(const Sample &s) {
    if (s.partition != Partition::train) {
        return Exclusion::partition;
    }
    if (s.locked) {
        return Exclusion::locked;
    }
    if (!s.allowed) {
        return Exclusion::access;
    }
    if (s.approved) {
        return Exclusion::approved;
    }
    return s.quarantined ? Exclusion::quarantine : Exclusion::none;
}
} // namespace

Scope::Scope(data::Version snapshot, std::span<const Sample> samples,
             std::span<const data::Membership> links, data::Limits limits)
    : snapshot_(snapshot) {
    limits.check(samples.size());
    limits.emit(samples.size());
    size_t bytes = 0;
    limits.charge(bytes, samples.size(), sizeof(Member) + sizeof(data::Ref));
    std::vector<data::Ref> keys;
    keys.reserve(samples.size());
    for (auto &row : samples) {
        if (row.ref.key.dataset != snapshot.id) {
            throw std::invalid_argument("Foreign review sample");
        }
        keys.push_back(row.ref);
    }
    constexpr data::Relation grouped[]{data::Relation::duplicate, data::Relation::video,
                                       data::Relation::capture, data::Relation::views};
    limits.bytes -= bytes;
    data::Components groups(keys, links, grouped, limits);
    members_.reserve(samples.size());
    for (auto &row : samples) {
        limits.check();
        auto reason = exclude(row);
        members_.push_back({row, groups.leader(row.ref), reason});
        eligible_ += reason == Exclusion::none;
    }
    std::ranges::sort(members_, {}, [](auto &row) { return row.sample.ref; });
}

size_t Scope::index(data::Ref ref) const {
    auto it = std::ranges::lower_bound(members_, ref, {}, [](auto &row) { return row.sample.ref; });
    if (it == members_.end() || it->sample.ref != ref) {
        throw std::invalid_argument("Unknown or stale sample");
    }
    return it - members_.begin();
}

std::vector<data::Ref> Scope::expand(data::Ref ref, data::Limits limits) const {
    limits.check(members_.size());
    auto group = members_[index(ref)].group;
    std::vector<data::Ref> result;
    size_t bytes = 0;
    for (auto &m : members_) {
        if (m.group == group && m.exclusion == Exclusion::none) {
            limits.emit(result.size() + 1);
            limits.charge(bytes, 1, sizeof(data::Ref));
            result.push_back(m.sample.ref);
        }
    }
    return result;
}

} // namespace didpix::apps::review
