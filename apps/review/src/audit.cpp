#include <didpix/apps/review/audit.hpp>
#include <algorithm>
#include <numeric>

namespace didpix::apps::review {

namespace {

std::vector<Entry> &section(Manifest &m, ann::Verdict verdict) {
    switch (verdict) {
    case ann::Verdict::confirm:
        return m.confirmed;
    case ann::Verdict::correct:
        return m.corrected;
    case ann::Verdict::reject:
        return m.rejected;
    case ann::Verdict::defer:
        return m.deferred;
    default:
        throw std::invalid_argument("Unknown review disposition");
    }
}

} // namespace

Audit::Audit(Queue queue, std::vector<Visit> visits, data::Limits limits)
    : queue_(std::move(queue)), visits_(std::move(visits)) {
    auto &items = queue_.items;
    limits.check(items.size());
    limits.check(visits_.size());
    size_t bytes = 0;
    limits.charge(bytes, items.size(), 3 * sizeof(size_t));
    index_.assign(items.size(), visits_.size());
    std::vector<size_t> positions(items.size());
    std::iota(positions.begin(), positions.end(), 0);
    auto key = [&](size_t i) { return items[i].sample.ref; };
    std::ranges::sort(positions, {}, key);
    auto identity = [&](size_t i) { return key(i).key; };
    if (std::ranges::adjacent_find(positions, {}, identity) != positions.end() ||
        slots(queue_.config.budget, items.size()).total != items.size() ||
        slots(queue_.config.budget, items.size()).audit != queue_.audit ||
        queue_.audit > items.size()) {
        throw std::invalid_argument("Invalid frozen queue");
    }
    for (size_t i = 0; i < visits_.size(); ++i) {
        limits.check();
        auto &row = visits_[i];
        auto it = std::ranges::lower_bound(positions, row.sample, {}, key);
        if (!row.duration_ms || it == positions.end() || key(*it) != row.sample ||
            index_[*it] != visits_.size()) {
            throw std::invalid_argument("Duplicate, stale or unmeasured visit");
        }
        index_[*it] = i;
    }
    std::vector<data::Id> ids;
    size_t count = 0;
    for (size_t i = 0; i < items.size(); ++i) {
        limits.check();
        auto &pick = items[i];
        if ((i < queue_.audit) != (pick.reason == Reason::audit) ||
            pick.sample.ref.key.dataset != queue_.snapshot.id ||
            exclusion(pick.sample) != Exclusion::none) {
            throw std::invalid_argument("Ineligible audit entry");
        }
        auto v = visit(i);
        if (!v) {
            limits.emit(++count);
            manifest_.pending.push_back(i);
            continue;
        }
        for (size_t j = 0; j < v->decisions.size(); ++j) {
            limits.emit(++count);
            limits.charge(bytes, 1, sizeof(Entry) + sizeof(data::Id));
            auto &d = v->decisions[j];
            auto &f = d.finding();
            if (f.snapshot != queue_.snapshot || f.sample != v->sample) {
                throw std::invalid_argument("Stale decision evidence");
            }
            ids.push_back(f.id);
            section(manifest_, d.event().verdict).push_back({i, j});
        }
    }
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Repeated finding identity");
    }
}

const Visit *Audit::visit(size_t position) const & {
    auto i = index_.at(position);
    return i == visits_.size() ? nullptr : &visits_[i];
}

const Decision &Audit::decision(Entry entry) const & {
    auto row = visit(entry.position);
    if (!row || !entry.decision) {
        throw std::out_of_range("No disposition at this entry");
    }
    return row->decisions.at(*entry.decision);
}

std::vector<Entry> Audit::trace(eval::Id truth, std::optional<eval::Id> prediction,
                                data::Limits limits) const {
    limits.check(index_.size());
    std::vector<Entry> out;
    size_t bytes = 0;
    for (size_t i = 0; i < index_.size(); ++i) {
        auto row = visit(i);
        if (!row) {
            continue;
        }
        for (size_t j = 0; j < row->decisions.size(); ++j) {
            limits.check();
            auto &cell = row->decisions[j].finding().cell;
            if (cell && cell->truth == truth && cell->prediction == prediction) {
                limits.emit(out.size() + 1);
                limits.charge(bytes, 1, sizeof(Entry));
                out.push_back({i, j});
            }
        }
    }
    return out;
}

} // namespace didpix::apps::review
