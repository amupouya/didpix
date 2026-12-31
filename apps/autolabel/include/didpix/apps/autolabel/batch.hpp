#pragma once
/// @file
/// @brief One in-flight batch with ordered delivery and explicit acknowledgement.
#include <didpix/apps/autolabel/run.hpp>

namespace didpix::apps::autolabel {
struct Job {
    Ticket ticket;
    uint64_t layout;
    size_t input_bytes;
    Exclusion excluded = Exclusion::none;
};
enum class Status { proposals, empty, excluded, stale, failed, incomplete, cancelled };
enum class Reason {
    none,
    protected_source,
    outdated,
    oversized,
    fixed_tail,
    provider,
    interrupted,
    mismatched
};

struct Outcome {
    size_t index;
    Status status;
    Reason reason;
    std::optional<Delivery> delivery = {};
};
enum class Ack { committed, refused, unknown };

struct Cursor {
    data::Version plan;
    size_t total, next = 0, pending = 0;
};

struct Work {
    data::Version plan;
    size_t count;
    /// Read lightweight descriptors only. The dispatch callback owns decoded media.
    std::function<Job(size_t)> describe;
    Live live;
    std::function<std::vector<Delivery>(std::span<const Ticket>, std::stop_token)> dispatch;
    /// Persist outcomes atomically for this range, then acknowledge. A thrown sink is ambiguous.
    std::function<Ack(std::span<const Outcome>)> sink;
    std::function<Ack(Cursor)> reconcile = {};
};
enum class Pause { done, stopped, backpressure, uncertain };

struct Progress {
    Cursor cursor;
    Pause state;
    size_t calls = 0;

    /// When stopped, the suffix [next,total) was cancelled and remains resumable.
    [[nodiscard]] size_t remaining() const noexcept { return cursor.total - cursor.next; }
};

/// At most one group plus one lookahead descriptor. Checkpoint after every successful sink.
[[nodiscard]] Progress generate(const Work &, Cursor, std::stop_token stop = {});
} // namespace didpix::apps::autolabel
