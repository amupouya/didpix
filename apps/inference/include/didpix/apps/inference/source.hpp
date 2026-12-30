#pragma once

/// @file
/// @brief Borrow decoded frames synchronously and preserve every offline request.

#include <didpix/media/seq.hpp>
#include <didpix/media/video.hpp>
#include <functional>

namespace didpix::apps::inference {

struct Key {
    uint64_t source, revision, ordinal;
    std::optional<int64_t> pts = {};
    bool operator==(const Key &) const = default;
};

/// The view expires when the receiver returns. Failure slots have no pixels.
struct Frame {
    Key key;
    media::FrameState state;
    std::optional<img::View> pixels;
};

using Receiver = std::function<void(const Frame &)>;

/// Each inventory row pins its own source and revision, independently of request order.
void images(std::span<const Key> inventory, std::span<const size_t> order,
            const media::OpenFrame &open, const Receiver &receive,
            const media::Limits &limits = {});

/// Consume a fresh sequential decoder. Requests must be nondecreasing. Repeat
/// ordinals reuse the same pixels. End of stream yields explicit missing slots.
void video(media::Video &decoder, uint64_t source, uint64_t revision, std::span<const size_t> order,
           const Receiver &receive, const media::Limits &limits = {});

} // namespace didpix::apps::inference
