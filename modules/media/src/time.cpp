#include <didpix/media/time.hpp>
#include <algorithm>

namespace didpix::media {

Timeline::Timeline(scene::Clock clock, std::span<const Stamp> frames, const Limits &limits)
    : clock_(clock) {
    limits.check(frames.size(), 1, limits.records);
    limits.check(frames.size(), sizeof(Stamp) + sizeof(SeekPoint), limits.decoded);
    stamps_.assign(frames.begin(), frames.end());
    index_.reserve(frames.size());
    std::optional<size_t> key;
    std::optional<int64_t> last;
    for (size_t i = 0; i < frames.size(); ++i) {
        if (!(i % 4096)) {
            limits.checkpoint();
        }
        auto x = frames[i];
        if (x.duration && *x.duration < 0) {
            throw std::invalid_argument("Negative frame duration");
        }
        if (!x.pts) {
            continue;
        }
        if (last && *last > *x.pts) {
            throw std::invalid_argument("Unmarked discontinuity");
        }
        last = x.pts;
        if (x.key) {
            key = i;
        }
        index_.push_back({i, key, clock.stamp(*x.pts)});
    }
}

std::optional<SeekPoint> Timeline::seek(scene::Time target, Seek mode, uint64_t tolerance) const {
    if (mode > Seek::nearest) {
        throw std::invalid_argument("Invalid seek mode");
    }

    // Search presentation times rather than assuming a constant frame rate. Equal times retain
    // distinct frame identities.
    auto pos = std::ranges::lower_bound(index_, target, {}, &SeekPoint::time);
    if (pos != index_.end() && pos->time == target) {
        return *pos;
    }
    if (mode == Seek::exact) {
        return {};
    }
    if (pos != index_.begin() && mode != Seek::next) {
        auto prior = std::prev(pos);
        if (mode == Seek::previous || pos == index_.end() ||
            scene::gap(prior->time, target) <= scene::gap(pos->time, target)) {
            pos = std::lower_bound(index_.begin(), pos, prior->time,
                                   [](auto x, auto time) { return x.time < time; });
        }
    } else if (mode == Seek::previous) {
        return {};
    }
    if (pos == index_.end() || scene::gap(pos->time, target) > tolerance) {
        return {};
    }
    return *pos;
}

std::span<const SeekPoint> Timeline::window(scene::Time first, scene::Time end) const & {
    if (first > end) {
        throw std::invalid_argument("Reversed presentation interval");
    }
    auto lower = [&](auto t) { return std::ranges::lower_bound(index_, t, {}, &SeekPoint::time); };
    return {lower(first), lower(end)};
}

} // namespace didpix::media
