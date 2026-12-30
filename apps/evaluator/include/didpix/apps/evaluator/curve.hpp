#pragma once

/// @file
/// @brief Build full precision-recall curves across overlap levels with bounded pair reuse.

#include <didpix/apps/evaluator/evidence.hpp>

namespace didpix::apps::evaluator {

/// Use all saved scores regardless of the display cutoff. The matching cap,
/// tie rule and ignored objects still apply. Levels must strictly increase.
/// The optional cache is measured in candidate pairs across the sweep.
[[nodiscard]] eval::Grid curves(const Evidence &evidence, std::span<const double> levels,
                                data::Limits limits = {}, size_t cache_pairs = 1u << 20);

} // namespace didpix::apps::evaluator
