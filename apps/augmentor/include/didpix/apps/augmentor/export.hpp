#pragma once

/// @file
/// @brief Export a concrete variation for Albumentations or return every unsupported stage.

#include <didpix/apps/augmentor/replay.hpp>

namespace didpix::apps::augmentor {

struct Blocker {
    std::optional<data::Id> stage;
    std::string reason;
};

struct Code {
    std::string python;
    std::vector<Blocker> unsupported;
};

/// Emit a deterministic Albumentations 2.0.8 transform for pixels and
/// Pascal VOC boxes. Host IDs stay outside floating-point arrays. Policy
/// evaluation and stochastic resampling are separate from this export.
[[nodiscard]] Code export_code(const Replay &replay, size_t max_bytes = 1u << 20);

} // namespace didpix::apps::augmentor
