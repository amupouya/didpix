#include <didpix/apps/annotator/track.hpp>

namespace didpix::apps::annotator {

Frame frame(const media::Timeline &video, scene::Id segment, size_t ordinal) {
    if (ordinal >= video.frames().size()) {
        throw std::out_of_range("Unknown video frame");
    }
    auto pts = video.frames()[ordinal].pts;
    Frame result{segment, ordinal, pts, {}};
    if (pts) {
        result.time = video.clock().stamp(*pts);
    }
    return result;
}

ann::Instant Timeline::resolve(Frame pin) const {
    if (!pin.time || frame(video, segment, pin.ordinal) != pin) {
        throw std::invalid_argument("Stale, missing or mismatched presentation time");
    }
    return {segment, *pin.time};
}

ann::TrackSample Timeline::sample(const ann::Track &track, Frame pin, std::uint64_t gap) const {
    return track.sample(resolve(pin), gap);
}

ann::Track Timeline::correct(const ann::Track &track, Frame pin,
                             std::shared_ptr<const ann::Attachment> shape,
                             ann::Visibility visibility, bool lock) const {
    auto at = resolve(pin);
    return track.correct({at, *pin.pts, std::move(shape), visibility, lock, false});
}

std::pair<ann::Track, ann::Track> Timeline::split(const ann::Track &track, Frame pin,
                                                  ann::TrackId left, ann::TrackId right) const {
    return track.split(resolve(pin), left, right);
}

ann::Track propagate(const Timeline &timeline, const ann::Track &track, Frame anchor,
                     std::span<const Candidate> input, std::uint64_t gap, media::Limits limits) {
    auto at = timeline.resolve(anchor);
    limits.check(input.size(), 1, limits.records);
    limits.check(input.size(), sizeof(ann::Keyframe), limits.decoded);
    std::vector<ann::Keyframe> before, after;
    for (auto &c : input) {
        limits.checkpoint();
        auto t = timeline.resolve(c.pin);
        if (t == at) {
            throw std::invalid_argument("Cannot replace the propagation anchor");
        }
        (t < at ? before : after).push_back({t, *c.pin.pts, c.shape, c.visibility, false, true});
    }
    limits.checkpoint();
    if (before.empty()) {
        return track.propagate(at, after, gap);
    }
    auto result = track.propagate(at, before, gap);
    if (after.empty()) {
        return result;
    }
    return result.propagate(at, after, gap);
}

} // namespace didpix::apps::annotator
