#pragma once

/// @file
/// @brief Replay the complete recipe from its pinned source for full-resolution delivery.

#include <didpix/apps/playground/preview.hpp>

namespace didpix::apps::playground {

/// Reopen the original revision through the host before calling. The host
/// guarantees that the dataset key and revision identify unchanged pixels.
/// Reject changed signatures and direct borrowing from the preview buffer.
/// This never promotes a preview or accepts a partial execution plan.
[[nodiscard]] Result output(const Preview &preview, Original original, size_t max_bytes = 1u << 30,
                            std::stop_token stop = {});

} // namespace didpix::apps::playground
