#pragma once

/// @file
/// @brief Lazy, ordered batches of independently encoded still frames.

#include <didpix/media/image.hpp>
#include <didpix/media/time.hpp>
#include <functional>

namespace didpix::media {

enum class FrameState { ready, missing, corrupt, unsupported };

struct SequenceFrame {
    std::size_t ordinal;
    Stamp stamp;
    FrameState state;
    std::optional<Image> image;
};

/// Resolve only requested ordinals. A missing source returns nullopt. Any
/// memory returned by a loader must survive until this frame is delivered.
using OpenFrame = std::function<std::optional<io::Reader>(std::size_t)>;
using ReceiveFrame = std::function<void(SequenceFrame &&)>;

/// Deliver one result per request, including repeats. Validate all positions
/// before opening the first source. Cancellation, I/O and budget errors
/// propagate, leaving the delivered prefix intact.
void sequence(const Timeline &timeline, std::span<const std::size_t> order, const OpenFrame &open,
              const ReceiveFrame &receive, const Limits &limits = {});

} // namespace didpix::media
