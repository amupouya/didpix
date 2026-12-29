#include <didpix/apps/explorer/inventory.hpp>
#include <algorithm>

namespace didpix::apps::explorer {

std::vector<LayoutMatch> layouts(const fmt::Layout &layout, std::span<const fmt::PairRule> rules,
                                 fmt::LayoutLimits limits) {
    if (rules.size() > limits.matches || rules.size() > limits.bytes / sizeof(LayoutMatch)) {
        throw std::length_error("Too many layout candidates");
    }
    std::vector<LayoutMatch> found;
    for (std::size_t i = 0; i < rules.size(); ++i) {
        LayoutMatch m{i, 0, 0, 0, 0};
        for (const auto &pair : layout.pair(rules[i], limits)) {
            using enum fmt::Association::Kind;
            switch (pair.kind) {
            case paired:
                ++m.paired;
                break;
            case missing:
                ++m.missing;
                break;
            case orphan:
                ++m.orphans;
                break;
            case ambiguous:
                ++m.ambiguous;
                break;
            }
        }
        if (m.paired || m.ambiguous) {
            found.push_back(m);
        }
    }
    return found;
}

bool Discovery::ready() const {
    return !ambiguous_paths && read &&
           (read->status == fmt::Status::verified || read->status == fmt::Status::partial);
}

Discovery discover(const fmt::Layout &layout, const fmt::Profiles &profiles,
                   std::span<const fmt::Evidence> facts, bool complete,
                   std::optional<fmt::PairRule> rule, std::optional<fmt::ProfileKey> selected,
                   fmt::LayoutLimits limits) {
    auto entries = layout.entries();
    if (entries.size() > limits.entries ||
        facts.size() > std::min(limits.matches, fmt::ProbeLimits{}.observations)) {
        throw std::length_error("Explorer inventory limit");
    }
    Discovery out;
    out.conflicts = layout.conflicts(limits);
    out.ambiguous_paths = !out.conflicts.empty();
    if (rule) {
        out.pairs = layout.pair(*rule, limits);
        out.ambiguous_paths |= std::ranges::any_of(out.pairs, [](const auto &pair) {
            return pair.kind == fmt::Association::Kind::ambiguous;
        });
    }

    // Index only probed resources. A mixed revision or duplicate ID cannot
    // establish which bytes the probe actually described.
    std::vector<data::Id> ids;
    if (facts.size() > limits.bytes / (sizeof(data::Id) + sizeof(const fmt::Entry *))) {
        throw std::length_error("Explorer evidence limit");
    }
    ids.reserve(facts.size());
    for (const auto &fact : facts) {
        ids.push_back(fact.resource);
    }
    std::ranges::sort(ids);
    ids.erase(std::ranges::unique(ids).begin(), ids.end());
    std::vector<const fmt::Entry *> sources(ids.size());
    if (!ids.empty()) {
        for (const auto &entry : entries) {
            if (limits.stop.stop_requested()) {
                throw data::Cancelled();
            }
            auto pos = std::ranges::lower_bound(ids, entry.key.id);
            if (pos == ids.end() || *pos != entry.key.id) {
                continue;
            }
            auto &source = sources[pos - ids.begin()];
            if (source) {
                throw std::invalid_argument("Ambiguous probe resource");
            }
            source = &entry;
        }
    }
    for (const auto &fact : facts) {
        auto pos = std::ranges::lower_bound(ids, fact.resource);
        auto source = sources[pos - ids.begin()];
        if (!source || fact.offset > source->size ||
            (fact.signal == fmt::Signal::structure &&
             (source->state != fmt::State::present || fact.offset == source->size))) {
            throw std::invalid_argument("Probe outside available inventory");
        }
    }
    out.format = profiles.match(facts, complete, selected, {.stop = limits.stop});
    if (out.format.state == fmt::Resolution::unique && out.format.candidates.front().available) {
        out.read = profiles.find(out.format.candidates.front().key)->describe(fmt::Operation::read);
    }
    return out;
}

Refresh refresh(const data::Snapshot &base, data::Manifest next,
                std::span<const data::Patch> patches, data::Limits limits) {
    limits.check(patches.size());
    limits.emit(patches.size());
    std::size_t bytes = 0;
    limits.charge(bytes, patches.size(), sizeof(data::Difference));
    std::vector<data::Difference> changes;
    changes.reserve(patches.size());
    data::CopyStats cost;
    auto snapshot = base.derive(std::move(next), patches, cost, limits);
    for (const auto &patch : patches) {
        limits.check();
        auto old = base.find(patch.key);
        auto current = snapshot.find(patch.key);
        if (old && current && current->ref.revision <= old->ref.revision) {
            throw std::invalid_argument("Sample revision must advance");
        }
        if (!old && !current) {
            throw std::invalid_argument("Unknown removal");
        }
        changes.push_back(data::compare(old, current, old || base.manifest().complete, limits));
    }
    return {std::move(snapshot), cost, std::move(changes)};
}

} // namespace didpix::apps::explorer
