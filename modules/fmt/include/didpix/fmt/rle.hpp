#pragma once

/// @file
/// @brief COCO column-major counts and CVAT cropped row-major masks.

#include <didpix/mask/dense.hpp>
#include <didpix/mask/runs.hpp>
#include <string>
#include <string_view>

namespace didpix::fmt::rle {
using Counts = std::vector<std::uint64_t>;
struct Limits {
    std::size_t counts = 1u << 24, runs = 1u << 24, events = 1u << 25, active = 1u << 22;
    std::uint64_t lines = 1u << 26;
    std::size_t bytes = 128u << 20;
    std::stop_token stop = {};
};
struct Info {
    std::uint64_t pixels, foreground;
    std::size_t counts;
};
/// Counts alternate zero and one spans, starting with background. Only
/// the first count may be zero. Shape is the full encoded region, depth one.
[[nodiscard]] Info inspect(std::span<const std::uint64_t> counts, mask::Shape shape,
                           const Limits &limits = {});
/// Inspect compressed COCO text in constant space.
[[nodiscard]] Info inspect(std::string_view text, mask::Shape shape, const Limits &limits = {});
/// The compressed COCO dialect requires each count to fit uint32.
[[nodiscard]] Counts unpack(std::string_view text, mask::Shape shape, const Limits &limits = {});
[[nodiscard]] std::string pack(std::span<const std::uint64_t> counts, mask::Shape shape,
                               const Limits &limits = {});

/// Convert between maximal horizontal runs and column-major COCO counts.
/// No dense plane is allocated. Coordinates always use width before height.
[[nodiscard]] Counts coco(const mask::Runs &mask, const Limits &limits = {});
[[nodiscard]] mask::Runs coco(mask::Shape shape, std::span<const std::uint64_t> counts,
                              const Limits &limits = {});
[[nodiscard]] mask::Runs coco(mask::Shape shape, std::string_view packed,
                              const Limits &limits = {});

/// The crop uses half-open image coordinates. Encoding rejects foreground
/// outside the requested crop, so a change of extent cannot silently clip it.
[[nodiscard]] Counts cvat(const mask::Runs &mask, mask::Window crop, const Limits &limits = {});
[[nodiscard]] mask::Runs cvat(mask::Shape image, mask::Window crop,
                              std::span<const std::uint64_t> counts, const Limits &limits = {});
} // namespace didpix::fmt::rle
