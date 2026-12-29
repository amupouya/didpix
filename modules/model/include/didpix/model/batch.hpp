#pragma once
/// @file
/// @brief Bounded inference over aligned tensor rows on one reusable worker.
#include <didpix/model/run.hpp>

namespace didpix::model {

struct Batch {
    /// Only these named inputs are sliced on axis zero. The rest are shared.
    std::vector<std::string> rows;
    /// A CUDA worker also caps rows by its combined I/O budget. The
    /// scheduler never retries an attempted inference after an allocation error.
    std::size_t max_rows;
    std::vector<std::string> outputs = {};
    Limits limits = {};
    Phase phase = Phase::inference;
};

struct Progress {
    std::size_t requested, delivered = 0, calls = 0, cancelled = 0;
};

/// Result ownership may be transferred to the sink. IDs are borrowed until
/// the callback returns. The next invocation starts only after it returns.
using Sink = std::function<void(std::span<const std::uint64_t>, Result &&)>;

/// All chunks use the same signature. Validate full and tail sizes before
/// the first dispatch. No implicit padding, packing, retries or dropped rows.
/// Kernel or sink failures propagate. Only prior successful deliveries stand.
[[nodiscard]] Progress batch(Session &session, std::span<const Input> inputs,
                             std::span<const std::uint64_t> ids, const Batch &spec,
                             const Sink &sink);
} // namespace didpix::model
