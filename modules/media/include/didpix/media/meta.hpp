#pragma once

/// @file
/// @brief Independent metadata inspection without a pixel decoder.

#include <didpix/media/encoded.hpp>
#include <optional>

namespace didpix::media {

/// Byte ranges are relative to the original cursor. JPEG ICC fragments
/// are returned in file order with their sequence numbers intact.
enum class Tag { exif, icc, xmp, gamma, srgb, text, other };

struct Segment {
    Tag tag;
    std::uint64_t offset, size;
};

struct Metadata {
    Format format;
    std::optional<unsigned> orientation;
    std::vector<Segment> segments;

    /// Count inspected header bytes, excluding skipped pixel and metadata payloads.
    std::size_t inspected = 0;
};

/// Read IFD0 in either TIFF byte order. Absence and an explicit normal
/// orientation (1) are distinct. Invalid offsets and conflicting tags fail.
[[nodiscard]] std::optional<unsigned> orientation(io::Reader exif, const Limits &limits = {});

/// Index JPEG application headers up to the first scan, PNG chunks or WebP
/// chunks. Payloads stay in the source. Never rotate or color-convert pixels.
[[nodiscard]] Metadata metadata(io::Reader source, const Limits &limits = {});

/// Reuse the detected format, payload and budgets of the open image.
[[nodiscard]] Metadata metadata(const EncodedImage &source);

/// Copy the exact stored payload for a selected metadata segment.
[[nodiscard]] Bytes payload(io::Reader source, Segment segment, const Limits &limits = {});

} // namespace didpix::media
