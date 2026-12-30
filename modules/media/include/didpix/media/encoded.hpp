#pragma once

/// @file
/// @brief One bounded input for still-image dispatch, metadata and decoding.

#include <didpix/media/probe.hpp>

namespace didpix::media {

/// PNG, JPEG and WebP share one immutable payload for the operation.
/// Other formats retain only their format tag so TIFF can stay windowed.
/// Borrowed bytes must remain unchanged for the lifetime of this object.
class EncodedImage {
public:
    explicit EncodedImage(io::Reader input, Limits limits = {});

    [[nodiscard]] Format format() const noexcept { return format_; }

    [[nodiscard]] const Limits &limits() const & noexcept { return limits_; }

    const Limits &limits() const && = delete;

    [[nodiscard]] std::span<const std::byte> bytes() const & noexcept {
        return owned_.empty() ? borrowed_ : std::span<const std::byte>(owned_);
    }

    std::span<const std::byte> bytes() const && = delete;

private:
    Limits limits_;
    Format format_;
    Bytes owned_;
    std::span<const std::byte> borrowed_;
};
} // namespace didpix::media
