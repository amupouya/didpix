#pragma once

/// @file
/// @brief Demand-driven TIFF and BigTIFF page access in stored coordinates.

#include <didpix/media/probe.hpp>
#include <didpix/img/view.hpp>
#include <memory>

namespace didpix::media {

struct Rect {
    std::uint32_t x, y, width, height;
};

struct Page {
    std::uint32_t width, height, block_width, block_height;
    img::Format color;
    tensor::DType type;
    unsigned orientation;
    bool tiled;
};

struct Region {
    tensor::Tensor pixels;
    std::size_t blocks;
};

/// Retain the reader and one private decoder. Serialize access to this handle.
/// Memory-backed sources must remain alive and immutable throughout its lifetime.
class Tiff {
public:
    explicit Tiff(io::Reader source, Limits limits = {});
    ~Tiff();

    /// Count the indexed image directories available for reading.
    [[nodiscard]] std::size_t pages() const;

    /// Describe one page without decoding the entire image.
    [[nodiscard]] Page page(std::size_t index);

    /// Decode intersecting strips or tiles only. The scratch ceiling is separate
    /// from the output limit. Returned pixels are HW or HWC in native byte order.
    [[nodiscard]] Region read(std::size_t index, Rect window, std::size_t scratch);

private:
    struct State;
    std::unique_ptr<State> state_;
};

/// Write a stack of independent pages. Zero tile size selects strips.
/// Positive tile sides must be multiples of sixteen.
[[nodiscard]] Bytes encode_tiff(std::span<const img::View> pages, std::uint32_t tile = 0,
                                const Limits &limits = {}, bool big = false);

} // namespace didpix::media
