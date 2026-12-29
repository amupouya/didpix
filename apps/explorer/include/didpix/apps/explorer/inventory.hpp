#pragma once

/// @file
/// @brief Resolve folder evidence and update a dataset index without opening media.

#include <didpix/data/diff.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/profile.hpp>

namespace didpix::apps::explorer {

/// Associations and collisions index the supplied layout. Profile witnesses index
/// the supplied facts. A format can be recognized even when reading is unsupported.
struct Discovery {
    std::vector<fmt::Association> pairs;
    std::vector<fmt::Collision> conflicts;
    fmt::Match format;
    std::optional<fmt::Support> read;
    bool ambiguous_paths = false;

    /// A partial profile still requires the caller to inspect its limitations.
    [[nodiscard]] bool ready() const;
};

/// Match structural facts against the exact inventory. Resource IDs identify entries.
/// Use a pairing rule for sidecar layouts. Container formats may have no sidecars.
[[nodiscard]] Discovery discover(const fmt::Layout &layout, const fmt::Profiles &profiles,
                                 std::span<const fmt::Evidence> facts, bool complete,
                                 std::optional<fmt::PairRule> rule = {},
                                 std::optional<fmt::ProfileKey> selected = {},
                                 fmt::LayoutLimits limits = {});

struct Refresh {
    data::Snapshot snapshot;
    data::CopyStats cost;
    std::vector<data::Difference> changes;
};

/// Apply only explicitly evidenced changes, never infer deletions from a partial scan.
/// Sorted patches must advance existing row revisions. Stable keys come from the host.
[[nodiscard]] Refresh refresh(const data::Snapshot &base, data::Manifest next,
                              std::span<const data::Patch> patches, data::Limits limits = {});

} // namespace didpix::apps::explorer
