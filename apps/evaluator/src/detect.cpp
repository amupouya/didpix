#include <didpix/apps/evaluator/detect.hpp>

namespace didpix::apps::evaluator {

Detection::Detection(Evidence evidence, data::Limits limits) : evidence_(std::move(evidence)) {
    auto p = evidence_.predictions();
    auto r = evidence_.references();
    limits.check(p.size());
    limits.check(r.size());
    size_t bytes = 0;
    limits.charge(bytes, p.size(), sizeof(eval::Event));
    limits.charge(bytes, r.size(), sizeof(eval::Event));
    auto quality = [&](size_t i, size_t j) { return evidence_.similarity(i, j, limits.stop); };
    matches_ = eval::match(p, r, quality, evidence_.protocol().matching, limits.stop);
    limits.emit(matches_.events.size());
    matches_.samples = evidence_.roster().size();
}

Source Detection::source(size_t event) const {
    auto &e = matches_.events.at(event);
    return evidence_.roster().source(e.reference ? e.reference->key.sample
                                                 : e.predicted->key.sample);
}

eval::Metric Detection::mean_overlap() const {
    long double sum = 0;
    for (auto &e : matches_.events) {
        if (e.status == eval::Status::hit) {
            sum += *e.quality;
        }
    }
    return eval::ratio(sum, matches_.counts.tp, eval::Missing::no_matches);
}

} // namespace didpix::apps::evaluator
