#include <didpix/apps/explorer/handoff.hpp>

namespace didpix::apps::explorer {

data::Selection select(const Page &page, std::optional<data::Id> role, data::Limits limits) {
    limits.check(page.items.size());
    if (!role) {
        return data::Selection(page.snapshot.version(), data::Level::sample, page.items, limits);
    }
    std::size_t bytes = 0;
    limits.charge(bytes, page.items.size(), sizeof(data::Subject));
    std::vector<data::Subject> views;
    views.reserve(page.items.size());
    for (std::size_t i = 0; i < page.items.size(); ++i) {
        limits.check();
        const auto &row = page.at(i);
        auto slot = row.role(*role);
        if (!slot || slot->state != data::Availability::available) {
            throw std::invalid_argument("Unavailable observation in selection");
        }
        views.push_back({row.ref, {}, role});
    }
    return data::Selection(page.snapshot.version(), data::Level::observation, views, limits);
}

Collection collect(const data::Snapshot &snapshot, const Query &query, data::Limits limits) {
    limits.check(snapshot.size());
    if (!snapshot.manifest().complete) {
        throw std::invalid_argument("Full selection requires complete membership");
    }
    auto result = page(snapshot, query, data::Limits::unlimited, {}, limits);
    return {select(result, {}, limits), result.examined, result.unknown};
}

Reopened reopen(const data::Selection &saved, const data::Snapshot &current, data::Limits limits) {
    auto evidence = saved.resolve(current, limits);
    for (const auto &item : evidence) {
        if (item.state != data::Resolution::unchanged) {
            return {std::move(evidence), {}};
        }
    }
    // A neighboring edit can bump a sample revision while preserving the
    // selected object. Use the resolved parent reference in the new snapshot.
    std::vector<data::Subject> items;
    std::size_t bytes = 0;
    limits.charge(bytes, evidence.size(), sizeof(data::Subject));
    items.reserve(evidence.size());
    for (const auto &item : evidence) {
        limits.check();
        items.push_back(*item.current);
    }
    return {std::move(evidence), data::Selection(current.version(), saved.level(), items, limits)};
}

} // namespace didpix::apps::explorer
