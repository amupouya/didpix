#include <didpix/apps/autolabel/run.hpp>
#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace didpix::apps::autolabel {
namespace detail {

void current(Requests requests, const Live &live, std::stop_token stop) {
    for (const auto &t : requests) {
        if (stop.stop_requested() || !fresh(t, live)) {
            throw std::runtime_error("Obsolete execution request");
        }
    }
}

void check(Requests requests, const ProfileRef &profile, Route route) {
    if (!profile || profile->spec().route != route || requests.empty()) {
        throw std::invalid_argument("Invalid execution route");
    }
    const auto &limit = profile->spec().limits;
    if (requests.size() > limit.items ||
        (limit.fixed_batch && requests.size() != limit.fixed_batch)) {
        throw std::length_error("Incompatible batch size");
    }
    bool ascending = true;
    auto previous = requests.front().slot;
    for (const auto &t : requests) {
        if (&t != requests.data() && t.slot <= previous) {
            ascending = false;
        }
        previous = t.slot;
        if (t.profile != profile) {
            throw std::invalid_argument("Mixed profiles");
        }
        validate(t);
    }
    if (!ascending && route == Route::local) {
        std::vector<uint64_t> slots;
        slots.reserve(requests.size());
        for (auto &t : requests) {
            slots.push_back(t.slot);
        }
        std::ranges::sort(slots);
        if (std::ranges::adjacent_find(slots) != slots.end()) {
            throw std::invalid_argument("Duplicate local request slot");
        }
    }
}

void authorize(const Grant &grant, Requests requests, unsigned fields, const Live &live,
               std::stop_token stop) {
    if (!fields || fields > 15 || (fields & ~grant.fields) || !grant.valid ||
        !std::ranges::equal(requests, grant.requests) || !grant.valid()) {
        throw std::invalid_argument("Missing or revoked service grant");
    }
    current(requests, live, stop);
    if (std::chrono::steady_clock::now() >= grant.expires || stop.stop_requested()) {
        throw std::runtime_error("Expired service request");
    }
}
} // namespace detail

using namespace detail;

std::vector<Delivery> hosted(Requests requests, unsigned fields, const Grant &grant,
                             const Live &live, const Service &call, std::stop_token stop) {
    check(requests, grant.profile, Route::hosted);
    if (!call) {
        throw std::invalid_argument("Missing transport");
    }
    std::vector<size_t> indices(requests.size());
    std::iota(indices.begin(), indices.end(), size_t{0});
    auto slot = [&](size_t i) { return requests[i].slot; };
    if (!std::ranges::is_sorted(indices, {}, slot)) {
        std::ranges::sort(indices, {}, slot);
    }
    if (std::ranges::adjacent_find(indices, {}, slot) != indices.end()) {
        throw std::invalid_argument("Duplicate request slot");
    }
    authorize(grant, requests, fields, live, stop);
    auto replies = call(requests, fields, grant.expires, stop);
    authorize(grant, requests, fields, live, stop);
    if (replies.size() != requests.size()) {
        throw std::invalid_argument("Incomplete service batch");
    }
    const auto &limits = grant.profile->spec().limits;
    auto bytes = limits.output;
    std::vector<Delivery> result(requests.size());
    std::vector<bool> received(requests.size());
    for (auto &reply : replies) {
        auto index = std::ranges::lower_bound(indices, reply.ticket.slot, {}, slot);
        if (index == indices.end() || received[*index] || reply.ticket != requests[*index] ||
            !reply.complete) {
            throw std::invalid_argument("Unexpected service response");
        }
        received[*index] = true;
        if (reply.items.size() > limits.candidates) {
            throw std::length_error("Excessive candidates");
        }
        for (const auto &e : reply.items) {
            if (e.ticket() != reply.ticket) {
                throw std::invalid_argument("Substituted candidate");
            }
            if (e.bytes() > bytes) {
                throw std::length_error("Service response exceeds budget");
            }
            bytes -= e.bytes();
        }
        result[*index] = std::move(reply);
    }
    return result;
}
} // namespace didpix::apps::autolabel
