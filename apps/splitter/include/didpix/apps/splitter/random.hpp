#pragma once

/// @file
/// @brief Seeded traversal of an ordered set of indivisible units.

#include <didpix/data/sample.hpp>

namespace didpix::apps::splitter {

/// Fisher-Yates permutation of [0,count). Use canonical component order to
/// keep results independent of input row order and standard library vendor.
[[nodiscard]] std::vector<size_t> permutation(size_t count, data::Id seed,
                                              data::Limits limits = {});
} // namespace didpix::apps::splitter
