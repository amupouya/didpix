#include <didpix/pipe/batch.hpp>
#include <algorithm>
#include <condition_variable>
#include <limits>
#include <mutex>
#include <thread>

namespace didpix::pipe {

namespace {

size_t slot_bytes(const Plan &plan, const TraceLimits &trace) {
    size_t bytes = plan.reserved();
    auto add = [&](size_t count) {
        if (count > std::numeric_limits<size_t>::max() - bytes) {
            throw std::length_error("Batch reservation overflow");
        }
        bytes += count;
    };
    // Stage products already own a plan block. Only borrowed source routes
    // need new storage to survive the call.
    for (auto output : plan.selection().outputs) {
        const auto slot = plan.graph().output(output);
        if (!slot.node) {
            add(plan.sources()[slot.port].bytes());
        }
    }
    if (trace.mode != TraceMode::off) {
        add(trace.evidence_bytes);
    }
    if (trace.mode == TraceMode::checkpoints || trace.mode == TraceMode::all) {
        add(trace.capture_bytes);
    }
    return bytes;
}

Receipt execute(const Runner &runner, Workspace &workspace, const Job &job,
                const TraceLimits &trace, std::stop_token stop) {
    if (stop.stop_requested()) {
        return {job.id, job.time, Delivery::cancelled};
    }
    if (!job.request) {
        return {job.id, job.time, Delivery::missing};
    }
    const auto &request = *job.request;
    try {
        auto result = runner.run_with(workspace, request.feeds, request.key, request.record,
                                      request.mode, trace, stop);
        return {job.id, job.time, Delivery::produced, std::make_unique<Result>(std::move(result))};
    } catch (...) {
        const auto status = stop.stop_requested() ? Delivery::cancelled : Delivery::failed;
        return {job.id, job.time, status, {}, std::current_exception()};
    }
}

void deliver(const Receipt &receipt, const Sink &sink, BatchReport &report) {
    sink(receipt);
    switch (receipt.status) {
    case Delivery::produced:
        ++report.produced;
        break;
    case Delivery::missing:
        ++report.missing;
        break;
    case Delivery::dropped:
        ++report.dropped;
        break;
    case Delivery::failed:
        ++report.failed;
        break;
    case Delivery::cancelled:
        ++report.cancelled;
        break;
    }
}

// Reserve a position before running a kernel. Even when later jobs finish
// first, the next result to deliver always has a slot in this ring.
class WindowQueue {
public:
    WindowQueue(size_t capacity, size_t count) : slots_(capacity), count_(count) {}

    std::optional<size_t> claim() {
        std::unique_lock lock(mutex_);
        space_.wait(
            lock, [&] { return closed_ || next_ == count_ || next_ - delivered_ < slots_.size(); });
        if (closed_ || next_ == count_) {
            return {};
        }
        return next_++;
    }

    void publish(size_t position, Receipt receipt) {
        {
            std::lock_guard lock(mutex_);
            slots_[position % slots_.size()] = std::move(receipt);
        }
        ready_.notify_one();
    }

    // Only the consumer advances delivered_. A producer cannot reuse this
    // position until the sink finishes and the previous payload is destroyed.
    void consume(const Sink &sink, BatchReport &report) {
        std::unique_lock lock(mutex_);
        auto &slot = slots_[delivered_ % slots_.size()];
        ready_.wait(lock, [&] { return slot.has_value(); });
        lock.unlock();
        deliver(*slot, sink, report);
        slot.reset();
        lock.lock();
        ++delivered_;
        lock.unlock();
        space_.notify_one();
    }

    void close() {
        {
            std::lock_guard lock(mutex_);
            closed_ = true;
        }
        space_.notify_all();
    }

private:
    std::mutex mutex_;
    std::condition_variable space_, ready_;
    std::vector<std::optional<Receipt>> slots_;
    size_t count_, next_ = 0, delivered_ = 0;
    bool closed_ = false;
};

void process(const Runner &runner, std::span<const Job> jobs, const Sink &sink,
             const BatchLimits &limits, std::stop_token stop, BatchReport &report) {
    const size_t workers = std::min(limits.workers, report.capacity);
    if (workers == 1) {
        Workspace workspace;
        for (const auto &job : jobs) {
            deliver(execute(runner, workspace, job, limits.trace, stop), sink, report);
        }
        return;
    }

    WindowQueue queue(report.capacity, jobs.size());
    std::stop_source cancel;
    std::stop_callback forward(stop, [&] { cancel.request_stop(); });
    std::vector<std::jthread> pool;
    pool.reserve(workers);
    try {
        for (size_t i = 0; i < workers; ++i) {
            pool.emplace_back([&] {
                Workspace workspace;
                while (auto index = queue.claim()) {
                    queue.publish(*index, execute(runner, workspace, jobs[*index], limits.trace,
                                                  cancel.get_token()));
                }
            });
        }
        for (size_t i = 0; i < jobs.size(); ++i) {
            queue.consume(sink, report);
        }
    } catch (...) {
        queue.close();
        cancel.request_stop();
        throw;
    }
    queue.close();
}

} // namespace

BatchReport batch(const Runner &runner, std::span<const Job> jobs, const Sink &sink,
                  BatchLimits limits, std::stop_token stop) {
    if (!sink || !limits.workers || !limits.queue || limits.flow < Flow::offline ||
        limits.flow > Flow::drop_newest || limits.trace.mode < TraceMode::off ||
        limits.trace.mode > TraceMode::all) {
        throw std::invalid_argument("Invalid batch configuration");
    }
    if (jobs.empty()) {
        return {};
    }
    BatchReport report;
    report.requested = jobs.size();
    report.bytes_per_slot = slot_bytes(runner.plan(), limits.trace);
    const auto fit = limits.bytes / report.bytes_per_slot;
    report.capacity = std::min({fit, limits.queue, jobs.size()});
    if (!report.capacity) {
        throw std::length_error("Batch budget cannot hold one request");
    }

    const auto cause = fit < limits.queue ? DropCause::bytes : DropCause::queue;
    auto drop = [&](std::span<const Job> victims) {
        for (const auto &job : victims) {
            deliver({job.id, job.time, Delivery::dropped, {}, {}, cause}, sink, report);
        }
    };
    const auto first = limits.flow == Flow::drop_oldest ? jobs.size() - report.capacity : 0;
    const auto end = limits.flow == Flow::drop_newest ? report.capacity : jobs.size();
    drop(jobs.first(first));
    process(runner, jobs.subspan(first, end - first), sink, limits, stop, report);
    drop(jobs.subspan(end));
    return report;
}

} // namespace didpix::pipe
