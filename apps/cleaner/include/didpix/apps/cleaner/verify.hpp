#pragma once

/// @file
/// @brief Reopen staged image bytes and compare every derived annotation in order.

#include <didpix/apps/cleaner/correct.hpp>
#include <didpix/apps/cleaner/encode.hpp>

namespace didpix::apps::cleaner {

/// Independent readback of a staged image and its ordered label records.
struct Readback {
    pipe::Origin origin;
    media::Bytes bytes;
    std::vector<pipe::Derived> labels;
};
enum class Issue { none, origin, payload, format, metadata, extent, pixels, count, label };

struct Check {
    Issue issue;
    std::optional<std::size_t> row = {};
    std::optional<double> psnr = {};

    [[nodiscard]] bool passed() const noexcept { return issue == Issue::none; }
};

/// Require the exact encoder output, then decode independently. Compare all
/// planar coordinates and label witnesses exactly, including clipped fragments.
/// Invalid streams propagate codec errors. The host must discard failed stages.
[[nodiscard]] Check verify(const Corrected &expected, Output policy,
                           std::span<const std::byte> encoded, const Readback &staged,
                           media::Limits limits = {});

} // namespace didpix::apps::cleaner
