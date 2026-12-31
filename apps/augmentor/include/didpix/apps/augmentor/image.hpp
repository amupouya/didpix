#pragma once

/// @file
/// @brief Execute recorded image stages into bounded reusable pixel buffers.

#include <didpix/apps/augmentor/replay.hpp>

namespace didpix::apps::augmentor {

struct Original {
    data::Ref ref;
    img::View pixels;
    [[nodiscard]] Source source() const noexcept;
};

struct Mapping {
    data::Id stage;
    pipe::Placement placement;
    bool horizontal;
};

/// Pixels borrow the workspace until its next render. An identity borrows
/// the original directly. Placement metadata is owned and can be retained.
struct Image {
    Source source;
    data::Version recipe;
    Seed seed;
    img::View pixels;
    std::vector<Mapping> maps;
};

/// Two alternating blocks are reused across variations. The byte limit
/// excludes the original and scratch memory internal to provider kernels.
class Workspace {
public:
    explicit Workspace(size_t max_bytes = 1u << 30) : limit_(max_bytes) {}

    [[nodiscard]] Image render(const Replay &replay, Original original,
                               std::stop_token stop = {}) &;

    /// Write the final stage directly into independent caller storage.
    /// An identity copies only logical rows. Destination and input must be
    /// disjoint from each other and from both workspace slots.
    [[nodiscard]] Image render_into(const Replay &replay, Original original, img::Writable output,
                                    std::stop_token stop = {}) &;

private:
    Image execute(const Replay &, Original, std::optional<img::Writable>, std::stop_token);
    size_t limit_;
    std::array<std::vector<std::byte>, 2> buffers_;
};

} // namespace didpix::apps::augmentor
