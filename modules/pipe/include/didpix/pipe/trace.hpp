#pragma once

/// @file
/// @brief Bounded, source-qualified evidence independent of execution and replay.

#include <didpix/pipe/graph.hpp>
#include <didpix/pipe/map.hpp>
#include <deque>
#include <functional>
#include <map>

namespace didpix::pipe {

enum class Change { unchanged, moved, clipped, occluded, dropped, ignored, review, unknown };
enum class Capture { uncaptured, stored, evicted, redacted, missing, oversized };
enum class TraceMode { off, decisions, checkpoints, all };

struct ChangeRecord {
    Element object;
    Change change;
    std::optional<double> visibility = {};
    std::optional<Id> policy = {};
    std::string reason = {};
};

/// One record per produced port. Input wires identify immediate predecessors.
/// A gap means that intervening operations or source evidence are unknown.
struct Event {
    Id stage;
    Operation operation;
    Id port;
    std::vector<Wire> inputs = {};
    std::vector<Origin> sources = {};
    std::vector<ChangeRecord> changes = {};
    std::optional<Placement> placement = {};
    std::vector<std::size_t> shape = {};
    std::string dtype = {};
    bool gap = false;
};

struct TraceLimits {
    TraceMode mode = TraceMode::decisions;
    std::size_t events = 65536;
    std::size_t evidence_bytes = 1u << 24;
    std::size_t capture_bytes = 0;
    std::vector<Id> checkpoints = {};
};

struct Entry {
    Event event;
    Capture capture;
    std::vector<std::byte> bytes;
};

struct FirstChanges {
    std::vector<Wire> outputs;
    bool incomplete;
};

/// Capture bytes are copied only at selected stages. FIFO eviction leaves
/// decisions intact. A full evidence budget marks the trace incomplete.
class Trace {
public:
    explicit Trace(TraceLimits limits = {});

    /// Submit events in dependency order. Return false if recording is off
    /// or metadata cannot fit. Missing and redacted inputs never store bytes.
    bool record(Event event, std::span<const std::byte> payload = {},
                Capture availability = Capture::stored, std::stop_token stop = {});

    /// Fill a selected checkpoint in its final allocation. The synchronous
    /// writer may not reenter this trace or retain the span. A failed writer
    /// neither publishes an event nor evicts an earlier checkpoint.
    using Writer = std::function<void(std::span<std::byte>)>;
    bool record_into(Event event, std::size_t bytes, const Writer &write,
                     std::stop_token stop = {});

    /// Whether this stage is configured for payload capture.
    [[nodiscard]] bool selects(Id stage) const noexcept;

    [[nodiscard]] std::span<const Entry> entries() const & noexcept { return entries_; }

    std::span<const Entry> entries() const && = delete;

    [[nodiscard]] bool truncated() const noexcept { return truncated_; }

    [[nodiscard]] std::size_t captured() const noexcept { return captured_; }

    [[nodiscard]] bool enabled() const noexcept { return limits_.mode != TraceMode::off; }

    /// Report the first observed change on each independent branch. Missing
    /// evidence cannot establish a cause, even if a later result is available.
    [[nodiscard]] FirstChanges earliest(Element object, std::stop_token stop = {}) const;

private:
    TraceLimits limits_;
    std::vector<Entry> entries_;
    std::map<std::pair<Id, Id>, std::size_t> index_;
    std::deque<std::size_t> retained_;
    std::size_t captured_ = 0;
    bool truncated_ = false;

    struct Payload;
    bool append(Event event, const Payload &payload, std::stop_token stop);
    void retain(Entry &entry, std::span<const std::byte> borrowed);
};

} // namespace didpix::pipe
