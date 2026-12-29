#include <didpix/ann/track.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::ann {

namespace {

auto lower(const std::vector<Keyframe> &keys, Instant at) {
    return std::ranges::lower_bound(keys, at, {}, &Keyframe::at);
}

bool mutable_sample(const Keyframe &keyframe) {
    return keyframe.generated && !keyframe.locked && keyframe.visibility != Visibility::outside &&
           keyframe.visibility != Visibility::lost;
}

} // namespace

Track::Track(TrackId id, ObjectId object, std::vector<Keyframe> keys, std::vector<TrackId> parents)
    : id_(id), object_(object), keys_(std::move(keys)), parents_(std::move(parents)) {
    if (!std::ranges::is_sorted(keys_, {}, &Keyframe::at)) {
        std::ranges::sort(keys_, {}, &Keyframe::at);
    }
    if (std::ranges::adjacent_find(keys_, {}, &Keyframe::at) != keys_.end()) {
        throw std::invalid_argument("Ambiguous track anchor");
    }
    for (const auto &k : keys_) {
        if (!k.shape || k.shape->object.id != object || k.visibility > Visibility::lost) {
            throw std::invalid_argument("Invalid track key");
        }
    }
    std::ranges::sort(parents_);
    if (std::ranges::binary_search(parents_, id) ||
        std::ranges::adjacent_find(parents_) != parents_.end()) {
        throw std::invalid_argument("Invalid track lineage");
    }
}

std::span<const Keyframe> Track::window(Instant begin, scene::Time end) const & {
    if (end < begin.time) {
        throw std::invalid_argument("Reversed track window");
    }
    return {lower(keys_, begin), lower(keys_, {begin.segment, end})};
}

TrackSample Track::sample(Instant at, std::uint64_t limit) const {
    auto it = lower(keys_, at);
    if (it != keys_.end() && it->at == at) {
        return {SampleKind::exact, {it->shape, &it->shape->geometry}};
    }
    if (it == keys_.end() || it == keys_.begin()) {
        return {SampleKind::gap};
    }
    return interpolate(*std::prev(it), *it, at, limit);
}

Track Track::correct(Keyframe key) const {
    if (key.generated) {
        throw std::invalid_argument("Expected a manual correction");
    }
    auto left = lower(keys_, key.at), right = left;
    if (right != keys_.end() && right->at == key.at) {
        if (right->locked) {
            throw std::invalid_argument("Locked key");
        }
        ++right;
    }
    while (left != keys_.begin() && std::prev(left)->at.segment == key.at.segment &&
           mutable_sample(*std::prev(left))) {
        --left;
    }
    while (right != keys_.end() && right->at.segment == key.at.segment && mutable_sample(*right)) {
        ++right;
    }
    std::vector<Keyframe> out(keys_.begin(), left);
    out.push_back(std::move(key));
    out.insert(out.end(), right, keys_.end());
    return {id_, object_, std::move(out), parents_};
}

Track Track::propagate(Instant anchor, std::span<const Keyframe> candidates,
                       std::uint64_t limit) const {
    auto start = lower(keys_, anchor);
    if (start == keys_.end() || start->at != anchor || start->visibility == Visibility::outside ||
        start->visibility == Visibility::lost) {
        throw std::invalid_argument("Missing propagation anchor");
    }
    if (candidates.empty()) {
        return *this;
    }
    std::vector<Keyframe> incoming(candidates.begin(), candidates.end());
    std::ranges::sort(incoming, {}, &Keyframe::at);
    auto lo = incoming.front().at, hi = incoming.back().at;
    if (lo.segment != anchor.segment || hi.segment != anchor.segment ||
        (lo <= anchor && anchor <= hi) || scene::gap(lo.time, anchor.time) > limit ||
        scene::gap(hi.time, anchor.time) > limit) {
        throw std::invalid_argument("Invalid propagation span");
    }
    for (const auto &k : incoming) {
        if (!mutable_sample(k)) {
            throw std::invalid_argument("Invalid generated key");
        }
    }
    auto left = lower(keys_, lo);
    auto right = std::ranges::upper_bound(keys_, hi, {}, &Keyframe::at);
    const auto first = hi < anchor ? left : std::next(start);
    const auto last = hi < anchor ? start : right;
    if (!std::all_of(first, last, mutable_sample)) {
        throw std::invalid_argument("Propagation crosses a protected anchor");
    }
    std::vector<Keyframe> out;
    // Replace generated keys only at supplied instants, preserving gaps.
    std::ranges::set_union(incoming, keys_, std::back_inserter(out), {}, &Keyframe::at,
                           &Keyframe::at);
    return {id_, object_, std::move(out), parents_};
}

std::pair<Track, Track> Track::split(Instant pivot, TrackId left, TrackId right) const {
    auto it = lower(keys_, pivot);
    if (left == right || it == keys_.begin() || it == keys_.end()) {
        throw std::invalid_argument("Invalid split");
    }
    return {Track(left, object_, {keys_.begin(), it}, {id_}),
            Track(right, object_, {it, keys_.end()}, {id_})};
}

Track Track::merge(const Track &other, TrackId result, Collision mode) const {
    if (other.object_ != object_ || mode > Collision::right) {
        throw std::invalid_argument("Incompatible tracks");
    }
    std::vector<Keyframe> out;
    auto a = keys_.begin(), b = other.keys_.begin();
    while (a != keys_.end() || b != other.keys_.end()) {
        if (b == other.keys_.end() || (a != keys_.end() && a->at < b->at)) {
            out.push_back(*a++);
        } else if (a == keys_.end() || b->at < a->at) {
            out.push_back(*b++);
        } else {
            if (mode == Collision::reject || (mode == Collision::left ? b : a)->locked) {
                throw std::invalid_argument("Unresolved track collision");
            }
            out.push_back(mode == Collision::left ? *a : *b);
            ++a;
            ++b;
        }
    }
    return {result, object_, std::move(out), {id_, other.id_}};
}

} // namespace didpix::ann
