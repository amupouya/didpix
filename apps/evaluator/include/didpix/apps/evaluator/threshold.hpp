#pragma once

/// @file
/// @brief Fit class cutoffs on validation and evaluate them unchanged on disjoint test samples.

#include <didpix/apps/evaluator/detect.hpp>

namespace didpix::apps::evaluator {

/// Calibration uses scored predictions only. Missed references have no
/// confidence, and ignored or capped detections are outside the population.
[[nodiscard]] eval::Calibration calibration(const Detection &run, eval::Id label, size_t bins = 10,
                                            data::Limits limits = {});

struct OperatingPoint {
    eval::Counts counts;
    eval::Rates rates;
    double cost;
};

/// One frozen decision per class observed on validation. Unseen classes have
/// no decision. Absent cutoffs reject every prediction, even score one.
class Thresholds {
public:
    Thresholds(const Detection &validation, eval::Costs costs, data::Limits limits = {});

    [[nodiscard]] const std::map<eval::Id, eval::Decision> &decisions() const & noexcept {
        return decisions_;
    }

    const std::map<eval::Id, eval::Decision> &decisions() const && = delete;

    [[nodiscard]] eval::Costs costs() const noexcept { return costs_; }

    [[nodiscard]] data::Version validation() const noexcept { return validation_.cohort(); }

    [[nodiscard]] std::map<eval::Id, OperatingPoint> test(const Detection &run,
                                                          data::Limits limits = {}) const;

private:
    Roster validation_;
    Protocol policy_;
    data::Version model_;
    eval::Costs costs_;
    std::map<eval::Id, eval::Decision> decisions_;
};

} // namespace didpix::apps::evaluator
