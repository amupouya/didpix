#pragma once

/// @file
/// @brief Stateful video demultiplexing, decoding and lossless file output.

#include <didpix/media/time.hpp>
#include <didpix/img/view.hpp>
#include <chrono>
#include <memory>

namespace didpix::media {

struct VideoInfo {
    int stream, width, height;
    scene::Clock clock;
    std::optional<std::int64_t> start, duration;
    std::string codec;
};

/// An owned RGB8 presentation frame. Timestamps use VideoInfo::clock ticks.
struct Frame {
    Stamp stamp;
    tensor::Tensor pixels;

    [[nodiscard]] img::View view() const & { return {pixels.read(), img::Format::rgb}; }

    img::View view() const && = delete;
};

/// One mutable decoder per active stream. Borrow memory or retain a positional
/// file reader. Decode in presentation order, including delayed frames at EOF.
class Video {
public:
    explicit Video(io::Reader input, Limits limits = {}, std::optional<int> stream = {});
    ~Video();

    /// Return the selected video stream's timing and image metadata.
    [[nodiscard]] VideoInfo info() const;

    /// Only a clean end of stream returns nullopt. Errors never simulate EOF.
    [[nodiscard]] std::optional<Frame> next();

    /// Seek to a prior keyframe and decode forward to the first PTS >= target.
    [[nodiscard]] std::optional<Frame> seek(std::int64_t target);

    /// Build a bounded time index from the remaining frames without RGB conversion.
    [[nodiscard]] Timeline index();

private:
    friend class Live;
    Video(std::string source, std::string driver, Limits limits, std::chrono::milliseconds timeout);
    struct State;
    std::unique_ptr<State> state_;
};

/// Encode RGB8 frames as lossless FFV1 in Matroska. PTS are explicit,
/// nonnegative and strictly increasing in milliseconds. No implicit audio.
struct VideoSample {
    img::View pixels;
    std::int64_t pts_ms;
};

/// Encode the supplied frames under the requested container and codec settings.
[[nodiscard]] Bytes encode_video(std::span<const VideoSample> frames, const Limits &limits = {});

} // namespace didpix::media
