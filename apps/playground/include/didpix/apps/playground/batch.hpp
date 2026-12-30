#pragma once

/// @file
/// @brief Process bounded sets of host-supplied originals with ordered per-item outcomes.

#include <didpix/apps/playground/run.hpp>
#include <exception>

namespace didpix::apps::playground {

/// Exactly one of result and error is present. The result is borrowed only
/// for the duration of the callback. Copy the exception_ptr to retain a failure.
struct Item {
    size_t index;
    data::Ref source;
    const Result *result;
    std::exception_ptr error;
};

struct Totals {
    size_t completed = 0, failed = 0;
};

using Receive = std::function<void(const Item &)>;

/// Process one source at a time in input order. Reuse plans across compatible
/// sources. Limits bound item count and live pixel workspace. Cancellation,
/// allocation failure and sink exceptions abort without visiting later items.
[[nodiscard]] Totals batch(const Recipe &recipe, std::span<const Original> sources,
                           const Receive &receive,
                           data::Limits limits = {.rows = 4096, .bytes = 1u << 30});

} // namespace didpix::apps::playground
