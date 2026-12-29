#pragma once

/// @file
/// @brief Metric depth errors with independent validity and prediction coverage.

#include <didpix/eval/metric.hpp>
#include <didpix/scene/depth.hpp>

namespace didpix::eval {
struct DepthReport {
    size_t total, valid, paired;
    Metric coverage, mae_m, rmse_m, abs_relative, delta;
    /// Linear position of the largest absolute error, first on ties.
    std::optional<size_t> worst;
};

/// Aligned readings must carry positive metric scale when valid. Delta is
/// the fraction of pairs with max(actual/reference,reference/actual)<factor.
[[nodiscard]] DepthReport depth(std::span<const scene::Reading> predictions,
                                std::span<const scene::Reading> references, double factor = 1.25,
                                std::stop_token stop = {});
} // namespace didpix::eval
