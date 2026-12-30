#pragma once

/// @file
/// @brief Bound a live queue and identify every local drop by source and ordinal.

#include <didpix/apps/inference/source.hpp>
#include <didpix/media/live.hpp>
#include <deque>

namespace didpix::apps::inference {

struct Packet {
    Key key;
    media::Frame frame;
};

struct Admission {
    bool retry;
    std::optional<Key> dropped;
};

/// One serialized queue per feed. Use wait on the upstream media::Live feed
/// for complete frame identities. An upstream counter cannot reconstruct lost IDs.
class Stream {
public:
    Stream(uint64_t source, uint64_t revision, size_t capacity, media::Overflow policy,
           size_t frame_bytes = 1u << 26);
    /// A retry leaves the frame owned by the caller and consumes no ordinal.
    [[nodiscard]] Admission offer(media::Frame &&frame);
    [[nodiscard]] std::optional<Packet> take();
    [[nodiscard]] media::Backlog counts() const noexcept;

private:
    uint64_t source_, revision_;
    size_t capacity_, bytes_, received_ = 0, delivered_ = 0, dropped_ = 0;
    media::Overflow policy_;
    std::deque<Packet> queue_;
};

} // namespace didpix::apps::inference
