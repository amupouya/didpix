#pragma once

/// @file
/// @brief Still image codecs with explicit channel order and sample precision.

#include <didpix/media/encoded.hpp>
#include <didpix/img/view.hpp>

namespace didpix::media {

struct ImageInfo {
    std::uint32_t width, height;
    img::Format color;
    tensor::DType type;

    /// Byte count of the decoded, tightly packed payload.
    [[nodiscard]] std::size_t size() const;
};

struct Image {
    ImageInfo info;
    tensor::Tensor pixels;

    [[nodiscard]] img::View view() const & { return {pixels.read(), info.color}; }

    img::View view() const && = delete;
};

/// Inspect only a bounded prefix. A header can be valid even when pixels are not.
[[nodiscard]] ImageInfo inspect_image(io::Reader input, const Limits &limits = {});

/// Preserve stored orientation. Use img::orient explicitly with the EXIF value.
[[nodiscard]] Image decode_image(io::Reader input, const Limits &limits = {});

/// Reuse the detected format, payload and budgets of the open image.
[[nodiscard]] Image decode_image(const EncodedImage &source);

/// PNG supports gray, RGB and RGBA at 8 or 16 bits. JPEG accepts 8-bit
/// gray or RGB. WebP accepts RGB or RGBA. No source metadata is copied.
struct Encoding {
    Format format = Format::png;
    int quality = 90;
    bool lossless = true;
};

/// Encode stored pixels with the selected codec and explicit loss policy.
[[nodiscard]] Bytes encode_image(img::View source, Encoding options = {},
                                 const Limits &limits = {});

/// Report which operations the configured image backend supports for this format.
[[nodiscard]] Capabilities image_capabilities(Format format);

} // namespace didpix::media
