#include <didpix/pipe/trace.hpp>
#include <algorithm>
#include <cmath>
#include <system_error>

namespace didpix::pipe {

namespace {

void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

// Debit only logical metadata. Image payloads have an independent budget.
bool fits(const Event &event, size_t &remaining, std::stop_token stop) {
    auto debit = [&](size_t count, size_t width = 1) {
        if (count > remaining / width) {
            return false;
        }
        remaining -= count * width;
        return true;
    };
    if (!debit(sizeof(Entry)) || !debit(event.inputs.size(), sizeof(Wire)) ||
        !debit(event.sources.size(), sizeof(Origin)) ||
        !debit(event.changes.size(), sizeof(ChangeRecord)) ||
        !debit(event.shape.size(), sizeof(size_t)) || !debit(event.dtype.size())) {
        return false;
    }
    for (const auto &record : event.changes) {
        poll(stop);
        if (record.change < Change::unchanged || record.change > Change::unknown ||
            (record.visibility && !(*record.visibility >= 0 && *record.visibility <= 1))) {
            throw std::invalid_argument("Invalid change evidence");
        }
        if (!debit(record.reason.size())) {
            return false;
        }
    }
    return true;
}

} // namespace

Trace::Trace(TraceLimits limits) : limits_(std::move(limits)) {
    if (limits_.mode < TraceMode::off || limits_.mode > TraceMode::all) {
        throw std::invalid_argument("Unknown trace mode");
    }
    std::ranges::sort(limits_.checkpoints);
}

void Trace::capture(Entry &entry, std::span<const std::byte> payload, Capture availability) {
    if (availability != Capture::stored) {
        entry.capture = availability;
        return;
    }
    const bool selected = limits_.mode == TraceMode::all ||
                          (limits_.mode == TraceMode::checkpoints &&
                           std::ranges::binary_search(limits_.checkpoints, entry.event.stage));
    if (!selected) {
        return;
    }
    if (payload.empty()) {
        entry.capture = Capture::missing;
        return;
    }
    if (payload.size() > limits_.capture_bytes) {
        entry.capture = Capture::oversized;
        return;
    }
    // A caller can re-submit a slice of a previous checkpoint. Retain
    // that allocation until the new copy is complete if it is evicted here.
    std::vector<std::byte> keep_alive;
    while (captured_ > limits_.capture_bytes - payload.size()) {
        auto &old = entries_[retained_.front()];
        captured_ -= old.bytes.size();
        const auto before = std::less<const std::byte *>{};
        if (!before(payload.data(), old.bytes.data()) &&
            before(payload.data(), old.bytes.data() + old.bytes.size())) {
            keep_alive.swap(old.bytes);
        } else {
            std::vector<std::byte>().swap(old.bytes);
        }
        old.capture = Capture::evicted;
        retained_.pop_front();
    }
    entry.bytes.assign(payload.begin(), payload.end());
    entry.capture = Capture::stored;
    captured_ += entry.bytes.size();
    retained_.push_back(entries_.size() - 1);
}

bool Trace::record(Event event, std::span<const std::byte> payload, Capture availability,
                   std::stop_token stop) {
    poll(stop);
    if (!enabled() || truncated_) {
        return false;
    }
    if (availability != Capture::stored && availability != Capture::redacted &&
        availability != Capture::missing && availability != Capture::uncaptured) {
        throw std::invalid_argument("Invalid capture availability");
    }
    size_t remaining = limits_.evidence_bytes;
    if (entries_.size() >= limits_.events || !fits(event, remaining, stop)) {
        truncated_ = true;
        return false;
    }
    const auto key = std::pair{event.stage, event.port};
    if (index_.contains(key)) {
        throw std::invalid_argument("Duplicate trace output");
    }
    for (const auto &wire : event.inputs) {
        if (wire.node && !index_.contains({*wire.node, wire.port})) {
            event.gap = true;
        }
    }
    const auto position = entries_.size();
    entries_.push_back({std::move(event), Capture::uncaptured, {}});
    index_.emplace(key, position);
    limits_.evidence_bytes = remaining;
    capture(entries_.back(), payload, availability);
    return true;
}

FirstChanges Trace::earliest(Element object, std::stop_token stop) const {
    poll(stop);
    FirstChanges result{{}, truncated_ || entries_.empty()};
    std::vector<bool> changed(entries_.size());
    bool observed = false;
    for (size_t i = 0; i < entries_.size(); ++i) {
        poll(stop);
        const auto &event = entries_[i].event;
        result.incomplete |= event.gap;
        for (const auto &wire : event.inputs) {
            if (!wire.node) {
                continue;
            }
            const auto parent = index_.find({*wire.node, wire.port});
            if (parent != index_.end() && parent->second < i && changed[parent->second]) {
                changed[i] = true;
            }
        }
        for (const auto &decision : event.changes) {
            if (decision.object != object) {
                continue;
            }
            observed = true;
            if (decision.change == Change::unknown) {
                result.incomplete = true;
            } else if (!changed[i] && decision.change != Change::unchanged) {
                result.outputs.push_back({event.stage, event.port});
                changed[i] = true;
            }
        }
    }
    result.incomplete |= !observed;
    return result;
}

} // namespace didpix::pipe
