#include <didpix/apps/evaluator/threshold.hpp>

#include <cmath>

namespace didpix::apps::evaluator {

namespace {

void check(const Detection &run, data::Limits limits) {
    auto &matches = run.matches();
    limits.check(matches.events.size());
    if (matches.protocol.confidence != 0 || matches.protocol.class_agnostic ||
        !run.evidence().model().complete_scores) {
        throw std::invalid_argument("Threshold analysis needs complete class-aware score lists");
    }
}

} // namespace

eval::Calibration calibration(const Detection &run, eval::Id label, size_t bins,
                              data::Limits limits) {
    check(run, limits);
    if (!run.evidence().protocol().accepts(label)) {
        throw std::invalid_argument("Unknown calibration class");
    }
    limits.emit(bins);
    size_t bytes = 0;
    limits.charge(bytes, bins, sizeof(eval::Bin));
    std::vector<eval::Trial> trials;
    for (auto &e : run.matches().events) {
        limits.check();
        if ((e.status == eval::Status::hit || e.status == eval::Status::extra) &&
            e.predicted->label == label) {
            limits.charge(bytes, 1, 2 * sizeof(eval::Trial) + sizeof(eval::Risk));
            trials.push_back({e.predicted->score, e.status == eval::Status::hit});
        }
    }
    auto result = eval::calibrate(trials, bins, limits.stop);
    limits.emit(result.risk.size());
    return result;
}

Thresholds::Thresholds(const Detection &run, eval::Costs costs, data::Limits limits)
    : validation_(run.evidence().roster()), policy_(run.evidence().protocol()),
      model_(run.evidence().model().version), costs_(costs) {
    check(run, limits);
    if (validation_.split() != eval::Split::validation) {
        throw std::invalid_argument("Tune only on validation");
    }
    size_t bytes = 0;
    limits.charge(bytes, run.evidence().predictions().size(), sizeof(eval::Point));
    auto summary = eval::summarize(run.matches(), policy_.interpolation);
    if (summary.classes.empty()) {
        throw std::invalid_argument("Empty validation evidence");
    }
    limits.emit(summary.classes.size());
    limits.charge(bytes, summary.classes.size(),
                  sizeof(eval::Curve) + sizeof(eval::Id) + sizeof(eval::Decision));
    for (auto &[id, curve] : summary.classes) {
        limits.check();
        decisions_.emplace(id, eval::choose(curve, validation_.split(), costs_));
    }
}

std::map<eval::Id, OperatingPoint> Thresholds::test(const Detection &run,
                                                    data::Limits limits) const {
    check(run, limits);
    auto &e = run.evidence();
    if (e.roster().split() != eval::Split::test || e.protocol() != policy_ ||
        e.model().version != model_ || e.roster().intersects(validation_)) {
        throw std::invalid_argument(
            "Expected independent test samples under the frozen model and policy");
    }
    size_t bytes = 0;
    limits.charge(bytes, run.evidence().predictions().size(), sizeof(eval::Point));
    auto summary = eval::summarize(run.matches(), policy_.interpolation);
    limits.emit(summary.classes.size());
    limits.charge(bytes, summary.classes.size(),
                  sizeof(eval::Curve) + sizeof(eval::Id) + sizeof(eval::Decision));
    std::map<eval::Id, OperatingPoint> result;
    for (auto &[id, curve] : summary.classes) {
        limits.check();
        auto it = decisions_.find(id);
        if (it == decisions_.end()) {
            throw std::invalid_argument("No validation decision for test class");
        }
        auto cutoff = it->second.cutoff;
        eval::Counts counts{0, 0, curve.references};
        // Score groups are descending. Later predictions cannot change an
        // earlier assignment in the provider's greedy matching protocol.
        for (auto &p : curve.points) {
            if (!cutoff || p.threshold < *cutoff) {
                break;
            }
            counts = p.counts;
        }
        auto cost = counts.fp * costs_.fp + counts.fn * costs_.fn;
        if (!std::isfinite(cost)) {
            throw std::range_error("Test cost overflow");
        }
        result.emplace(id, OperatingPoint{counts, eval::rates(counts), cost});
    }
    return result;
}

} // namespace didpix::apps::evaluator
