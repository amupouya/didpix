#pragma once

/// @file
/// @brief Deliver one authorized label artifact and its identity sidecar to temporary storage.

#include <didpix/apps/converter/plan.hpp>
#include <didpix/fmt/yolo_txt.hpp>

namespace didpix::apps::converter {

/// Called once per complete image, including a zero-byte negative label.
/// Borrowed arguments expire on return. Throw if either artifact cannot be staged.
using Store = std::function<void(const Sidecar &, std::span<const std::byte>)>;

/// Encode into bounded temporary memory before invoking the host. A successful
/// return counts label bytes only. Publication and rollback belong to the host.
[[nodiscard]] uint64_t stage(const Plan &plan, const Request &current, const Store &store,
                             const fmt::yolo_txt::Limits &limits = {});
} // namespace didpix::apps::converter
