#include <didpix/apps/autolabel/inbox.hpp>
#include <stdexcept>
#include <set>

namespace didpix::apps::autolabel {
Inbox::Inbox(size_t items, size_t bytes, size_t slots)
    : items_(items), bytes_(bytes), slots_(slots) {
    if (!items || !bytes || !slots) {
        throw std::invalid_argument("Invalid inbox limits");
    }
}

void Inbox::open(Ticket t) {
    validate(t);
    const auto slot = t.slot;
    auto it = pending_.find(slot);
    if (it != pending_.end() && t.attempt <= it->second.ticket.attempt) {
        throw std::invalid_argument("Superseded attempt");
    }
    if (it == pending_.end() && pending_.size() == slots_) {
        throw std::length_error("Request slot limit");
    }
    pending_.insert_or_assign(slot, Pending{std::move(t)});
}

void Inbox::close(uint64_t slot) {
    pending_.erase(slot);
}

const Evidence *Inbox::find(Id id) const & noexcept {
    auto it = entries_.find(id);
    return it == entries_.end() ? nullptr : &it->second.item;
}

namespace {
bool same(const Evidence &a, const Evidence &b) {
    const auto &x = a.candidate();
    const auto &y = b.candidate();
    return a.ticket().pin == b.ticket().pin && x.payload == y.payload && x.identity == y.identity &&
           x.confidence == y.confidence && bool(a.payload()) == bool(b.payload()) &&
           (!a.payload() || a.payload()->record().object.key == b.payload()->record().object.key);
}
} // namespace

Receipt Inbox::receive(Delivery delivery, const Live &live, const ann::Rejections &rejected,
                       std::stop_token stop) {
    const auto &t = delivery.ticket;
    if (!fresh(t, live)) {
        return {Admission::stale};
    }
    auto it = pending_.find(t.slot);
    if (it == pending_.end() || it->second.ticket != t) {
        return {Admission::stale};
    }
    if (!delivery.complete) {
        return {Admission::incomplete};
    }
    const auto &limits = t.profile->spec().limits;
    if (delivery.items.size() > limits.candidates) {
        return {Admission::full};
    }
    Receipt result{Admission::received};
    decltype(entries_) staged;
    decltype(order_) order;
    std::set<uint64_t> seen;
    auto position = sequence_;
    auto bytes = used_;
    auto output = limits.output;
    for (auto &item : delivery.items) {
        if (stop.stop_requested()) {
            return {Admission::incomplete};
        }
        const auto &c = item.candidate();
        const Id id{t.pin.source.snapshot.id, t.pin.source.document, c.id};
        if (item.ticket() != t || !seen.insert(c.id).second) {
            return {Admission::conflict};
        }
        if (item.bytes() > output) {
            return {Admission::full};
        }
        output -= item.bytes();
        if (const auto *old = find(id)) {
            if (!same(*old, item)) {
                return {Admission::conflict};
            }
            result.repeated.push_back(id);
        } else if (rejected.suppress(c)) {
            result.rejected.push_back(id);
        } else {
            if (it->second.received) {
                return {Admission::conflict};
            }
            if (staged.size() >= items_ - entries_.size() || item.bytes() > bytes_ - bytes ||
                position == UINT64_MAX) {
                return {Admission::full};
            }
            bytes += item.bytes();
            order.emplace(++position, id);
            staged.emplace(id, Entry{position, std::move(item)});
            result.admitted.push_back(id);
        }
    }
    if (stop.stop_requested()) {
        return {Admission::incomplete};
    }
    if (it->second.received || (!result.repeated.empty() && result.admitted.empty())) {
        result.state = Admission::duplicate;
    }
    // All allocations and checks precede publication, including those for the final item.
    entries_.merge(staged);
    order_.merge(order);
    sequence_ = position;
    used_ = bytes;
    it->second.received = true;
    return result;
}

Page Inbox::page(uint64_t after, size_t count) const {
    if (!count) {
        throw std::invalid_argument("Empty inbox page");
    }
    Page result{{}, after, false};
    auto it = order_.upper_bound(after);
    while (it != order_.end() && result.ids.size() < count) {
        result.ids.push_back(it->second);
        result.cursor = it++->first;
    }
    result.more = it != order_.end();
    return result;
}

bool Inbox::release(Id id) {
    auto it = entries_.find(id);
    if (it == entries_.end()) {
        return false;
    }
    used_ -= it->second.item.bytes();
    order_.erase(it->second.position);
    entries_.erase(it);
    return true;
}
} // namespace didpix::apps::autolabel
