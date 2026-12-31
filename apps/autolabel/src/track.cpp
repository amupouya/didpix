#include <didpix/apps/autolabel/track.hpp>
#include <didpix/scene/clock.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::autolabel {
namespace {
bool protected_key(const ann::Keyframe &key) {
    return key.locked || !key.generated || key.visibility == ann::Visibility::outside ||
           key.visibility == ann::Visibility::lost;
}

std::optional<ann::Instant> boundary(const ann::Track &track, Interval range) {
    auto keys = track.keys();
    auto at = std::ranges::lower_bound(keys, range.anchor, {}, &ann::Keyframe::at);
    if (at == keys.end() || at->at != range.anchor || at->locked ||
        at->visibility == ann::Visibility::outside || at->visibility == ann::Visibility::lost) {
        throw std::invalid_argument("Unavailable propagation anchor");
    }
    if (range.reverse) {
        while (at != keys.begin()) {
            if (protected_key(*--at)) {
                return at->at;
            }
        }
    } else {
        while (++at != keys.end()) {
            if (protected_key(*at)) {
                return at->at;
            }
        }
    }
    return {};
}

Barrier inspect(const Association &a, const ann::Track &track, Interval range,
                std::optional<ann::Instant> end, uint64_t frame, scene::Time previous) {
    const auto &k = a.key;
    if (a.gap) {
        return Barrier::gap;
    }
    if (a.track != track.id()) {
        return Barrier::ambiguous;
    }
    if (k.at.segment != range.anchor.segment) {
        return Barrier::cut;
    }
    if (range.reverse ? (a.frame >= frame || k.at.time >= previous)
                      : (a.frame <= frame || k.at.time <= previous)) {
        return Barrier::out_of_order;
    }
    if (scene::gap(k.at.time, previous) > range.max_gap_ns) {
        return Barrier::gap;
    }
    if (scene::gap(k.at.time, range.anchor.time) > range.max_span_ns) {
        return Barrier::limit;
    }
    if (!k.shape || k.visibility == ann::Visibility::lost ||
        k.visibility == ann::Visibility::outside) {
        return Barrier::lost;
    }
    if (protected_key(k) || (end && (range.reverse ? k.at <= *end : k.at >= *end))) {
        return Barrier::protected_key;
    }
    return Barrier::none;
}
} // namespace

Extension extend(const Ticket &t, const ann::Track &track, Interval range,
                 std::span<const Association> rows, std::stop_token stop) {
    validate(t);
    const auto &c = t.pin.context;
    if (t.profile->spec().task != Task::track || !c.target || c.target->id != track.object() ||
        (t.pin.source.segment && t.pin.source.segment != range.anchor.segment) ||
        (t.pin.source.frame && t.pin.source.frame != range.frame)) {
        throw std::invalid_argument("Foreign track anchor");
    }
    auto end = boundary(track, range);
    auto previous = range.anchor.time;
    auto frame = range.frame;
    auto status = Barrier::none;
    const auto &limits = t.profile->spec().limits;
    std::vector<ann::Keyframe> keys;
    const size_t cap = std::min(limits.candidates, limits.workspace / sizeof(ann::Keyframe));
    keys.reserve(std::min(rows.size(), cap));
    for (auto &a : rows) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Track extension cancelled");
        }
        if (keys.size() == cap) {
            status = Barrier::limit;
            break;
        }
        status = inspect(a, track, range, end, frame, previous);
        if (status != Barrier::none) {
            break;
        }
        if (a.key.shape->object != *c.target) {
            status = Barrier::ambiguous;
            break;
        }
        keys.push_back(a.key);
        frame = a.frame;
        previous = a.key.at.time;
    }
    if (keys.empty()) {
        return {0, status, {}};
    }
    auto slots = limits.output / sizeof(ann::Keyframe);
    if (keys.size() > slots || track.keys().size() > slots - keys.size()) {
        throw std::length_error("Track output budget");
    }
    return {
        keys.size(), status,
        std::make_shared<const ann::Track>(track.propagate(range.anchor, keys, range.max_span_ns))};
}
} // namespace didpix::apps::autolabel
