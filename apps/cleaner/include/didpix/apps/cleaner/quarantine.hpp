#pragma once

/// @file
/// @brief Stage reviewed exclusions and retain the complete inverse dataset.

#include <didpix/apps/cleaner/keep.hpp>
#include <didpix/data/change.hpp>

namespace didpix::apps::cleaner {

/// Pin the approved base and next manifest. If the dataset has versioned
/// partitions or group tables, supply their checked replacements as well.
struct Approval {
    data::Id operation;
    data::Version expected;
    data::Manifest next;
    const data::Tables *tables = nullptr;
};

/// Explicit quality exclusions require complete evidence and no reviewed objects.
/// For duplicates supply the full cohort, its direct evidence and approved keeper.
/// The returned preview owns the restoration manifest and prior correspondence.
/// Apply only after review. Use Preview::compensate to restore under a new revision.
[[nodiscard]] data::Preview quarantine(const data::Dataset &base, const Approval &approval,
                                       std::span<const Copy> copies,
                                       std::optional<data::Ref> keeper = {},
                                       std::span<const Comparison> evidence = {},
                                       data::Limits limits = {});

} // namespace didpix::apps::cleaner
