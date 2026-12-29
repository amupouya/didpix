#pragma once

/// @file
/// @brief Versioned queues for consumers that depend only on data.select.

#include <didpix/apps/explorer/page.hpp>

namespace didpix::apps::explorer {

/// Export exactly the visible rows. An optional role restricts the selection
/// to an available observation on every row. Never drop unavailable rows silently.
[[nodiscard]] data::Selection select(const Page &page, std::optional<data::Id> role = {},
                                     data::Limits limits = {});

struct Collection {
    data::Selection matches;
    std::size_t examined, unknown;
};

/// Explicitly scan a complete snapshot. If the scan budget is insufficient,
/// fail instead of handing off a truncated queue as the complete result.
[[nodiscard]] Collection collect(const data::Snapshot &snapshot, const Query &query,
                                 data::Limits limits);

struct Reopened {
    std::vector<data::Resolved> evidence;
    std::optional<data::Selection> ready;
};

/// Restore the entire ordered selection only if every subject resolves unchanged.
/// Otherwise return per-item reasons and leave the original queue untouched.
[[nodiscard]] Reopened reopen(const data::Selection &saved, const data::Snapshot &current,
                              data::Limits limits = {});

} // namespace didpix::apps::explorer
