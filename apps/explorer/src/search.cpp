#include <didpix/apps/explorer/search.hpp>
#include <algorithm>

namespace didpix::apps::explorer {

Gallery gallery(const Page &page, std::optional<data::Id> label, ann::Layer layer,
                data::Limits limits) {
    data::Selection samples(page.snapshot.version(), data::Level::sample, page.items, limits);
    auto distribution = data::summarize(page.snapshot, samples, layer, limits);
    std::vector<data::Subject> items;
    std::size_t bytes = 0;
    for (std::size_t i = 0; i < page.items.size(); ++i) {
        const auto &row = page.at(i);
        if (row.quarantined) {
            continue;
        }
        for (const auto &item : row.labels) {
            limits.check();
            if ((!label || item.label == *label) &&
                row.document(item.focus.document)->layer == layer) {
                limits.charge(bytes, 1, sizeof(data::Subject));
                items.push_back({row.ref, item.focus});
            }
        }
    }
    return {data::Selection(page.snapshot.version(), data::Level::object, items, limits),
            std::move(distribution)};
}

Changes changes(const data::Snapshot &before, const data::Snapshot &after, std::size_t count,
                std::optional<data::DiffCursor> cursor, data::Limits limits) {
    Changes result{data::diff(before, after, count, false, cursor, limits), {}};
    std::size_t bytes = 0;
    for (const auto &d : result.differences.rows) {
        if (!d.before) {
            continue;
        }
        const auto &old = *before.find(d.before->key);
        auto now = d.after ? after.find(d.after->key) : nullptr;
        for (const auto &slot : old.slots) {
            limits.check();
            if (slot.state != data::Availability::available) {
                continue;
            }
            const auto *current = now ? now->role(slot.role) : nullptr;
            if (current && !now->quarantined && slot.asset && slot == *current &&
                old.metadata == now->metadata) {
                continue;
            }
            limits.charge(bytes, 1, sizeof(data::Subject));
            limits.emit(result.expired.size() + 1);
            result.expired.push_back({old.ref, {}, slot.role});
        }
    }
    return result;
}

Signature signature(data::Subject subject, data::Version profile, img::View gray) {
    return {subject, profile, img::phash(gray)};
}

Ranking similar(const data::Selection &scope, const Signature &example,
                std::span<const Signature> rows, std::size_t count, int max_distance,
                data::Limits limits) {
    if (!example.hash || !count || max_distance < 0 || max_distance > 64 ||
        scope.items().size() != rows.size()) {
        throw std::invalid_argument("Invalid similarity request");
    }
    limits.check(rows.size());
    const auto capacity = std::min(count, rows.size());
    std::size_t bytes = 0;
    limits.charge(bytes, capacity, sizeof(Neighbor));
    Ranking result;
    auto &heap = result.candidates;
    heap.reserve(capacity);
    // Keep only the best k entries. The worst retained candidate is at the root.
    for (std::size_t i = 0; i < rows.size(); ++i) {
        limits.check();
        const auto &row = rows[i];
        if (row.subject != scope.items()[i] || row.profile != example.profile) {
            throw std::invalid_argument("Incompatible visual descriptor");
        }
        if (row.subject == example.subject) {
            continue;
        }
        if (!row.hash) {
            ++result.missing;
            continue;
        }
        Neighbor item{img::hamming(*row.hash, *example.hash), row.subject};
        if (item.distance > max_distance) {
            continue;
        }
        if (heap.size() == capacity) {
            if (!(item < heap.front())) {
                continue;
            }
            std::ranges::pop_heap(heap);
            heap.pop_back();
        }
        limits.emit(heap.size() + 1);
        heap.push_back(item);
        std::ranges::push_heap(heap);
    }
    std::ranges::sort_heap(heap);
    return result;
}

} // namespace didpix::apps::explorer
