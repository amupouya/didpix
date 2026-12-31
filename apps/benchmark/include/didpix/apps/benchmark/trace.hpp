#pragma once
/// @file All timestamps and durations are nanoseconds. Stage intervals may overlap.
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace didpix::apps::benchmark {
using Tick = uint64_t;
enum class Stage {
    queue,
    read,
    media_decode,
    prepare,
    upload,
    execute,
    download,
    decode,
    postprocess,
    render,
    deliver
};
enum class Clock { wall, device };
enum class Completion { ready, submitted, combined };

struct Interval {
    Stage stage;
    Tick begin, end;
    Clock clock = Clock::wall;
    Completion completion = Completion::ready;
    uint64_t bytes = 0;
    bool operator==(const Interval &) const = default;
};

/// Wall times are offsets from the batch start. Device times use their own epoch.
/// A submitted operation is diagnostic only. It is never a completed kernel latency.
class Trace {
public:
    void record(Interval event);
    [[nodiscard]] std::optional<Interval> at(Stage stage) const;

    [[nodiscard]] const std::vector<Interval> &events() const & noexcept { return events_; }

    void check(Tick elapsed) const;
    bool operator==(const Trace &) const = default;

private:
    std::vector<Interval> events_;
};
enum class Status { done, rejected, dropped, failed, cancelled };

struct Receipt {
    Status status = Status::done;
    /// Optional enqueue-to-delivery latency measured by the host, including queueing.
    std::optional<Tick> latency{};
    bool late = false;
    bool operator==(const Receipt &) const = default;
};

struct Observation {
    size_t first = 0, count = 0, worker = 0;
    Tick start = 0, elapsed = 0;
    Trace trace;
    /// Empty for a fully completed batch. Otherwise one record per offered item, in order.
    std::vector<Receipt> receipts;
    bool operator==(const Observation &) const = default;
};

void validate(const Observation &sample, Tick wall);
[[nodiscard]] std::string name(Stage stage);
} // namespace didpix::apps::benchmark
