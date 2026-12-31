#include <didpix/apps/autolabel/batch.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::autolabel {
namespace {
using Results = std::vector<Outcome>;

Results failure(size_t first, size_t count, Reason why) {
    Results out;
    out.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        out.push_back({first + i, Status::failed, why});
    }
    return out;
}

Results execute(const Work &work, std::span<const Ticket> group, Progress &p,
                std::stop_token stop) {
    const auto first = p.cursor.next;
    const auto &limit = group.front().profile->spec().limits;
    if (limit.fixed_batch && group.size() != limit.fixed_batch) {
        return failure(first, group.size(), Reason::fixed_tail);
    }
    std::vector<Delivery> replies;
    try {
        ++p.calls;
        replies = work.dispatch(group, stop);
    } catch (const std::exception &) {
        if (stop.stop_requested()) {
            return {};
        }
        return failure(first, group.size(), Reason::provider);
    }
    if (stop.stop_requested()) {
        return {};
    }
    if (replies.size() != group.size()) {
        return failure(first, group.size(), Reason::mismatched);
    }
    Results out;
    out.reserve(group.size());
    size_t left = limit.output;
    for (size_t i = 0; i < group.size(); ++i) {
        auto &r = replies[i];
        if (r.ticket != group[i] ||
            std::ranges::any_of(r.items, [&](auto &e) { return e.ticket() != group[i]; })) {
            return failure(first, group.size(), Reason::mismatched);
        }
        if (!fresh(group[i], work.live)) {
            out.push_back({first + i, Status::stale, Reason::outdated});
        } else if (!r.complete) {
            out.push_back({first + i, Status::incomplete, Reason::interrupted});
        } else {
            if (r.items.size() > limit.candidates) {
                return failure(first, group.size(), Reason::oversized);
            }
            for (auto &e : r.items) {
                if (e.bytes() > left) {
                    return failure(first, group.size(), Reason::oversized);
                }
                left -= e.bytes();
            }
            auto status = r.items.empty() ? Status::empty : Status::proposals;
            out.push_back({first + i, status, Reason::none, std::move(r)});
        }
    }
    return out;
}

/// A rejected or stale descriptor ends the compatible prefix without rereading it.
Results collect(const Work &w, Progress &p, std::optional<Job> &next, std::stop_token stop) {
    const auto first = p.cursor.next;
    std::vector<Ticket> group;
    size_t left = 0, capacity = 1;
    uint64_t layout = 0;
    while (group.size() < capacity && group.size() < p.remaining() && !stop.stop_requested()) {
        if (!next) {
            next = w.describe(first + group.size());
        }
        auto &job = *next;
        auto &t = job.ticket;
        if (!group.empty() &&
            (job.excluded != Exclusion::none || t.profile != group.front().profile ||
             job.layout != layout || job.input_bytes > left)) {
            break;
        }
        if (job.excluded != Exclusion::none) {
            next.reset();
            return {{first, Status::excluded, Reason::protected_source}};
        }
        validate(t);
        if (group.empty()) {
            const auto &b = t.profile->spec().limits;
            capacity = std::min(p.remaining(), b.fixed_batch ? b.fixed_batch : b.items);
            left = b.input;
            layout = job.layout;
            if (job.input_bytes > left) {
                next.reset();
                return failure(first, 1, Reason::oversized);
            }
            group.reserve(capacity);
        }
        if (!fresh(t, w.live)) {
            if (!group.empty()) {
                break;
            }
            next.reset();
            return {{first, Status::stale, Reason::outdated}};
        }
        left -= job.input_bytes;
        group.push_back(std::move(t));
        next.reset();
    }
    if (stop.stop_requested()) {
        return {};
    }
    return execute(w, group, p, stop);
}
} // namespace

Progress generate(const Work &work, Cursor cursor, std::stop_token stop) {
    if (cursor.plan != work.plan || cursor.total != work.count || cursor.next > work.count ||
        cursor.pending > work.count - cursor.next || !work.describe || !work.live ||
        !work.dispatch || !work.sink) {
        throw std::invalid_argument("Invalid continuation or callbacks");
    }
    Progress p{cursor, Pause::done};
    auto &c = p.cursor;
    if (c.pending) {
        auto verified = work.reconcile ? work.reconcile(c) : Ack::unknown;
        if (verified == Ack::unknown) {
            return {c, Pause::uncertain};
        }
        if (verified == Ack::committed) {
            c.next += c.pending;
        }
        c.pending = 0;
    }
    std::optional<Job> next;
    while (c.next < c.total) {
        if (stop.stop_requested()) {
            p.state = Pause::stopped;
            break;
        }
        auto out = collect(work, p, next, stop);
        if (out.empty() || stop.stop_requested()) {
            p.state = Pause::stopped;
            break;
        }
        c.pending = out.size();
        Ack ack = Ack::unknown;
        try {
            ack = work.sink(out);
        } catch (...) {
            p.state = Pause::uncertain;
            break;
        }
        if (ack == Ack::unknown) {
            p.state = Pause::uncertain;
            break;
        }
        c.pending = 0;
        if (ack == Ack::refused) {
            p.state = Pause::backpressure;
            break;
        }
        c.next += out.size();
    }
    return p;
}
} // namespace didpix::apps::autolabel
