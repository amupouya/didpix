#include <didpix/apps/evaluator/compare.hpp>

#include <string>

namespace didpix::apps::evaluator {

namespace {

// The provider uses scalar tokens. Intern the two distinct versions locally
// after checking shared ownership. Never truncate a dataset-qualified version.
eval::Versions tokens(const Evidence &e, bool labels, eval::Id revision) {
    auto &p = e.protocol();
    auto frame = p.frame ? std::to_string(p.frame->id) : "source";
    return {e.roster().cohort().id,
            labels ? 0 : revision,
            labels ? revision : 0,
            p.schema.id,
            std::to_string(static_cast<int>(p.geometry)),
            frame,
            std::to_string(static_cast<int>(p.units())),
            std::to_string(static_cast<int>(p.visibility))};
}

} // namespace

Change compare(const Detection &before, const Detection &after, data::Limits limits) {
    auto &a = before.evidence(), &b = after.evidence();
    bool same_model = &a.model() == &b.model();
    bool same_labels = &a.labels() == &b.labels();
    if (&a.roster() != &b.roster() || &a.protocol() != &b.protocol() || same_model == same_labels ||
        a.model().complete_scores != b.model().complete_scores) {
        throw std::invalid_argument("Change one side of the same frozen evaluation only");
    }
    auto previous = same_model ? a.labels().version : a.model().version;
    auto current = same_model ? b.labels().version : b.model().version;
    if (previous == current) {
        throw std::invalid_argument("Ambiguous change version");
    }
    auto &r = a.roster();
    limits.check(r.size());
    limits.check(before.matches().events.size());
    limits.check(after.matches().events.size());
    size_t bytes = 0;
    limits.charge(bytes, r.size(), sizeof(eval::Difference) + sizeof(data::Ref));
    limits.charge(bytes, before.matches().events.size(), sizeof(size_t));
    limits.charge(bytes, after.matches().events.size(), sizeof(size_t));
    auto result =
        eval::compare({tokens(a, same_model, 1), r.samples(), before.matches()},
                      {tokens(b, same_model, 2), r.samples(), after.matches()}, limits.stop);
    limits.emit(result.evidence.size());
    auto fixed = same_model ? a.model().version : a.labels().version;
    Change out{result.change,
               previous,
               current,
               fixed,
               r.cohort(),
               a.protocol().schema,
               r.size(),
               result.before,
               result.after,
               {},
               std::move(result.evidence)};
    out.sources.reserve(out.differences.size());
    for (auto &d : out.differences) {
        out.sources.push_back(r.source(d.sample).ref);
    }
    return out;
}

} // namespace didpix::apps::evaluator
