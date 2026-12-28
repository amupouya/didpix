#pragma once

#include <didpix/ann/object.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/ann/visibility.hpp>
#include <didpix/scene/clock.hpp>
#include <didpix/scene/sensor.hpp>
#include <memory>
#include <utility>

namespace didpix::ann {

using TrackId = std::uint64_t;

struct Instant {
    scene::Id segment;
    scene::Time time;
    auto operator<=>(const Instant &) const = default;
};

/// One sample per instant in a track. Keep coincident cameras in Views.
/// Pin validated immutable attachments, including original sensor and sample.
struct Keyframe {
    Instant at;
    std::int64_t tick;
    std::shared_ptr<const Attachment> shape;
    Visibility visibility = Visibility::visible;
    bool locked = false, generated = false;
};

enum class SampleKind : std::uint8_t {
    exact,
    interpolated,
    gap,
    barrier,
    incompatible,
    unsupported
};

struct TrackSample {
    SampleKind kind;
    std::shared_ptr<const Geometry> geometry = {};
};

enum class Collision : std::uint8_t { reject, left, right };

/// Linear coordinates and extents. OBB angles follow the shortest directed
/// arc in radians. Only corresponding joints and matching frames interpolate.
[[nodiscard]] TrackSample interpolate(const Keyframe &a, const Keyframe &b, Instant at,
                                      std::uint64_t max_gap_ns);

class Track {
public:
    Track(TrackId id, ObjectId object, std::vector<Keyframe> keys,
          std::vector<TrackId> parents = {});
    [[nodiscard]] TrackId id() const noexcept { return id_; }
    [[nodiscard]] ObjectId object() const noexcept { return object_; }
    [[nodiscard]] std::span<const Keyframe> keys() const & noexcept { return keys_; }
    std::span<const Keyframe> keys() const && = delete;
    [[nodiscard]] std::span<const TrackId> parents() const & noexcept { return parents_; }
    std::span<const TrackId> parents() const && = delete;
    [[nodiscard]] std::span<const Keyframe> window(Instant begin, scene::Time end) const &;
    std::span<const Keyframe> window(Instant, scene::Time) const && = delete;
    [[nodiscard]] TrackSample sample(Instant at, std::uint64_t max_gap_ns) const;

    /// Replace or insert a manual anchor. Drop only adjacent generated
    /// spans up to another anchor, cut, barrier or lock.
    [[nodiscard]] Track correct(Keyframe key) const;

    /// Preview only. Candidates must be on one side of the anchor and
    /// cannot cross another manual key, lock, cut or unsupported gap.
    [[nodiscard]] Track propagate(Instant anchor, std::span<const Keyframe> candidates,
                                  std::uint64_t max_gap_ns) const;
    [[nodiscard]] std::pair<Track, Track> split(Instant pivot, TrackId left, TrackId right) const;
    [[nodiscard]] Track merge(const Track &other, TrackId result,
                              Collision mode = Collision::reject) const;

private:
    TrackId id_;
    ObjectId object_;
    std::vector<Keyframe> keys_;
    std::vector<TrackId> parents_;
};

} // namespace didpix::ann
