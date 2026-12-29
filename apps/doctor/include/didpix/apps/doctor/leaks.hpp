#pragma once

/// @file
/// @brief Inspect existing partitions and verify cross-split copy candidates.

#include <didpix/apps/doctor/report.hpp>
#include <didpix/data/split.hpp>
#include <cstddef>

namespace didpix::apps::doctor {

/// A candidate signature must use the same algorithm and profile across the
/// batch. Optional bytes hold complete original resources or canonical pixels.
/// The caller keeps these immutable throughout the comparison.
struct Copy {
    data::Ref sample;
    data::Id partition;
    data::Fingerprint signature;
    std::span<const std::byte> bytes;
};

/// One cross-partition witness per affected sample. Only byte equality is
/// conclusive. Missing bytes produce a review candidate, never an exact match.
void copies(Report &report, std::span<const Copy> rows);

/// Interpret a validated assignment without moving members. The returned
/// finding endpoints can be passed to split.components().path on demand.
void leaks(Report &report, const data::Split &split);

} // namespace didpix::apps::doctor
