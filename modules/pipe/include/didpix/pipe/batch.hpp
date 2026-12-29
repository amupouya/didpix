#pragma once

/// @file
/// @brief Ordered delivery of bounded offline sequences and live bursts.

#include <didpix/pipe/run.hpp>
#include <exception>

namespace didpix::pipe {

/// All three inputs are borrowed for the duration of batch().
struct Request {
    std::span<const Feed> feeds;
    const RunKey &key;
    const Recording &record;
    ReplayMode mode = ReplayMode::exact;
};

/// An absent request explicitly represents a missing observation. Times
/// need not be unique or monotonic. Delivery follows submission order.
struct Job {
    Id id;
    std::int64_t time;
    std::optional<Request> request;
};

enum class Flow { offline, drop_oldest, drop_newest };
enum class Delivery { produced, missing, dropped, failed, cancelled };
enum class DropCause { queue, bytes };

struct Receipt {
    Id id;
    std::int64_t time;
    Delivery status;
    std::unique_ptr<const Result> result = {};
    std::exception_ptr error = {};
    std::optional<DropCause> cause = {};
};

struct BatchLimits {
    std::size_t workers = 1;
    std::size_t queue = 8;
    std::size_t bytes = 1u << 30;
    Flow flow = Flow::offline;
    TraceLimits trace = {.mode = TraceMode::off};
};

struct BatchReport {
    std::size_t requested = 0, produced = 0, missing = 0, dropped = 0, failed = 0, cancelled = 0;
    std::size_t capacity = 0, bytes_per_slot = 0;
};

using Sink = std::function<void(const Receipt &)>;

/// Offline delivery blocks admission until the sink returns a slot. In live
/// mode the span is one simultaneous burst. Only the selected end is dropped.
/// The sink runs on the caller thread, once per job, even after cancellation.
/// A throwing sink aborts the batch and joins all workers before rethrowing.
///
/// Each slot covers planned blocks, scratch, identity copies and configured
/// trace payloads. Caller storage, data retained by the sink, runtime metadata
/// and private allocations inside providers are outside this logical budget.
[[nodiscard]] BatchReport batch(const Runner &runner, std::span<const Job> jobs, const Sink &sink,
                                BatchLimits limits = {}, std::stop_token stop = {});

} // namespace didpix::pipe
