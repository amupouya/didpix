#pragma once

/// @file
/// @brief Evaluate one operating point and retain source-linked matches and exclusions.

#include <didpix/apps/evaluator/evidence.hpp>

namespace didpix::apps::evaluator {

/// One frozen evaluation. The full roster includes empty negative samples.
/// Counts include only scored events. Matching retains ignored and filtered rows.
class Detection {
public:
    explicit Detection(Evidence evidence, data::Limits limits = {});

    [[nodiscard]] const Evidence &evidence() const & noexcept { return evidence_; }

    const Evidence &evidence() const && = delete;

    [[nodiscard]] const eval::Matches &matches() const & noexcept { return matches_; }

    const eval::Matches &matches() const && = delete;

    [[nodiscard]] eval::Rates rates() const { return eval::rates(matches_.counts); }

    [[nodiscard]] Source source(size_t event) const;
    /// Mean geometric overlap of true positives, distinct from count-based IoU.
    [[nodiscard]] eval::Metric mean_overlap() const;

private:
    Evidence evidence_;
    eval::Matches matches_;
};

} // namespace didpix::apps::evaluator
