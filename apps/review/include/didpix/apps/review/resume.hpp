#pragma once

/// @file
/// @brief Resume frozen queues by identity and bound the read-ahead window.

#include <didpix/apps/review/queue.hpp>

namespace didpix::apps::review {

/// Store this cursor alongside the immutable queue manifest. IDs must
/// never be reused for a different selection on the same snapshot.
struct Cursor {
    data::Version snapshot;
    data::Id queue;
    std::size_t position;
    std::optional<data::Ref> next;
    bool operator==(const Cursor &) const = default;
};

[[nodiscard]] Cursor cursor(const Queue &queue, std::size_t position = 0);
/// Consume only the exact pending item. The original cursor stays usable
/// after a failed host transaction. A deferred item belongs in the audit log.
[[nodiscard]] Cursor advance(const Queue &queue, Cursor current, data::Ref completed);

struct Window {
    std::size_t begin, count, bytes;
    bool blocked;
};

/// Sizes are aligned to the entire queue. An unknown or oversized next
/// read stops the contiguous window. Do not fetch it speculatively.
[[nodiscard]] Window prefetch(const Queue &queue, Cursor current,
                              std::span<const std::optional<std::size_t>> sizes,
                              std::size_t max_items, std::size_t max_bytes);

} // namespace didpix::apps::review
