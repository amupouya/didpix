#include <didpix/apps/evaluator/slice.hpp>

#include <algorithm>

namespace didpix::apps::evaluator {

namespace {

eval::Sizes sizes(const Evidence &e, data::Limits limits) {
    eval::Sizes out;
    auto collect = [&](auto &rows, auto aligned, auto &dest) {
        for (size_t i = 0; i < rows.size(); ++i) {
            limits.check();
            if (auto size = rows[i].object.size) {
                dest.emplace(aligned[i].key, *size);
            }
        }
    };
    collect(e.model().rows, e.predictions(), out.predictions);
    collect(e.labels().rows, e.references(), out.references);
    return out;
}

} // namespace

Slice slice(const Detection &run, eval::Filter filter, data::Limits limits) {
    auto &e = run.evidence();
    auto &r = e.roster();
    limits.check(r.size());
    limits.check(run.matches().events.size());
    size_t bytes = 0;
    if (filter.size) {
        limits.charge(bytes, e.predictions().size(), sizeof(eval::Key) + sizeof(double));
        limits.charge(bytes, e.references().size(), sizeof(eval::Key) + sizeof(double));
    }
    auto selected = eval::slice(run.matches(), r.samples(), filter,
                                filter.size ? sizes(e, limits) : eval::Sizes{}, limits.stop);
    limits.emit(selected.events.size());
    limits.emit(selected.samples.size());
    limits.charge(bytes, selected.samples.size(), sizeof(data::Ref));
    limits.charge(bytes, selected.events.size(), sizeof(size_t));
    limits.charge(bytes, selected.counts.fp + selected.counts.fn, sizeof(Error));
    Slice out{filter, {}, selected.counts, eval::rates(selected.counts), std::move(selected.events),
              {}};
    out.samples.reserve(selected.samples.size());
    out.errors.reserve(out.counts.fp + out.counts.fn);
    for (auto id : selected.samples) {
        out.samples.push_back(r.source(id).ref);
    }
    for (auto i : out.events) {
        limits.check();
        auto &event = run.matches().events[i];
        if (event.status == eval::Status::hit) {
            continue;
        }
        auto id = event.reference ? event.reference->key.object : event.predicted->key.object;
        auto label = event.reference ? event.reference->label : event.predicted->label;
        out.errors.push_back({r.cohort(), e.model().version, e.labels().version, run.source(i).ref,
                              event.status, id, label});
    }
    return out;
}

Causes attribute(const Slice &selected, std::span<const Finding> findings, data::Limits limits) {
    limits.check(selected.errors.size());
    limits.check(findings.size());
    size_t bytes = 0;
    limits.charge(bytes, selected.errors.size(), sizeof(const Error *) + 1);
    std::vector<const Error *> index;
    index.reserve(selected.errors.size());
    for (auto &error : selected.errors) {
        index.push_back(&error);
    }
    auto key = [](const Error *p) -> const Error & { return *p; };
    std::ranges::sort(index, {}, key);
    std::vector<bool> seen(index.size());
    Causes out{0, 0, index.size()};
    for (auto &row : findings) {
        limits.check();
        auto it = std::ranges::lower_bound(index, row.error, {}, key);
        auto i = it - index.begin();
        if (it == index.end() || **it != row.error || seen[i] || row.cause < Cause::model ||
            row.cause > Cause::unresolved) {
            throw std::invalid_argument("Duplicate or unrelated review finding");
        }
        seen[i] = true;
        out.model += row.cause == Cause::model;
        out.annotation += row.cause == Cause::annotation;
        out.unresolved -= row.cause != Cause::unresolved;
    }
    return out;
}

} // namespace didpix::apps::evaluator
