#include <didpix/apps/explorer/page.hpp>

namespace didpix::apps::explorer {
namespace {

data::Filter predicate(const Query &q) {
    using data::Field;
    using data::Op;
    if ((q.file && *q.file > ann::LabelFile::present) ||
        (q.examination && *q.examination > ann::Examination::negative)) {
        throw std::invalid_argument("Unknown coverage filter");
    }
    std::vector<data::Term> terms;
    terms.reserve(17);
    terms.push_back(q.include_quarantined ? data::Term{Field::id, Op::exists, {}}
                                          : data::Term{Field::quarantined, Op::equal, {false}});
    auto range = [&](Field field, const auto &bounds) {
        if (bounds) {
            terms.push_back({field, Op::range, {bounds->first, bounds->second}, q.role});
            terms.push_back({Field::id, Op::both, {}});
        }
    };
    auto equal = [&](Field field, auto value) {
        if (value) {
            terms.push_back({field, Op::equal, {static_cast<data::Id>(*value)}});
            terms.push_back({Field::id, Op::both, {}});
        }
    };
    range(Field::width, q.width);
    range(Field::height, q.height);
    range(Field::aspect, q.aspect);
    range(Field::count, q.objects);
    equal(Field::label, q.label);
    equal(Field::file, q.file);
    equal(Field::examination, q.examination);
    // Cursor equality checks the complete filter value before entering data.
    return data::Filter({}, data::Match::sample, std::move(terms));
}

} // namespace

const data::Sample &Page::at(std::size_t index) const & {
    const auto ref = items.at(index).sample;
    const auto *row = snapshot.find(ref.key);
    if (!row || row->ref != ref) {
        throw std::invalid_argument("Stale page reference");
    }
    return *row;
}

Page page(const data::Snapshot &snapshot, const Query &query, std::size_t count,
          std::optional<Cursor> after, data::Limits limits) {
    limits.check();
    std::optional<data::Resume> resume;
    if (after) {
        if (after->query != query) {
            throw std::invalid_argument("Explorer filter changed");
        }
        resume = data::Resume{after->snapshot, {}, after->last};
    }
    auto hits = predicate(query).page(snapshot, count, {}, resume, limits);
    std::optional<Cursor> next;
    if (hits.next) {
        next = Cursor{query, snapshot.version(), hits.next->last};
    }
    return {snapshot, std::move(hits.items), next, hits.examined, hits.unknown, hits.complete};
}

} // namespace didpix::apps::explorer
