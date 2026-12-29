#pragma once

/// @file
/// @brief Interleaved image views over checked tensor storage.

#include <didpix/tensor/view.hpp>
#include <didpix/tensor/layout.hpp>
#include <cstdint>
#include <span>

namespace didpix::img {

using tensor::DType;

/// Interpret stored channels in the declared order and color space.
enum class Format : std::uint8_t { gray, rgb, bgr, rgba, bgra, hsv, lab, ycrcb };

/// Count stored channels, including alpha when present.
[[nodiscard]] int channels(Format format);

/// Non-owning HW (gray) or interleaved HWC image. The caller retains the
/// backing store. Use tensor slices to select a frame, plane or batch item.
/// Supports aligned u8, u16 and f32 with positive, possibly padded rows.
/// Floating RGB and gray use [0,1] for color conversion. OpenCV kernels
/// accept at most INT_MAX channel samples per invocation. Use an ROI for tiles.
template <class Byte>
class BasicView {
public:
    /// Validate the tensor layout and channel count without copying its pixels.
    BasicView(const tensor::BasicView<Byte> &data, Format format);

    [[nodiscard]] int rows() const noexcept { return rows_; }

    [[nodiscard]] int cols() const noexcept { return cols_; }

    [[nodiscard]] Format format() const noexcept { return format_; }

    [[nodiscard]] DType dtype() const noexcept { return type_; }

    /// Return the byte distance between consecutive row starts, including padding.
    [[nodiscard]] std::size_t step() const noexcept { return step_; }

    [[nodiscard]] std::span<Byte> bytes() const noexcept { return data_; }

    /// Excludes row padding.
    [[nodiscard]] std::span<Byte> row(int y) const;

    /// A zero-copy crop. Coordinates and extents are in pixels.
    [[nodiscard]] BasicView roi(int x, int y, int width, int height) const;

    /// Borrow the same image with read-only pixel access.
    [[nodiscard]] BasicView<const std::byte> read() const noexcept;

private:
    template <class>
    friend class BasicView;

    BasicView(std::span<Byte> data, int rows, int cols, std::size_t step, Format fmt, DType type)
        : data_(data), rows_(rows), cols_(cols), step_(step), format_(fmt), type_(type) {}

    std::span<Byte> data_;
    int rows_, cols_;
    std::size_t step_;
    Format format_;
    DType type_;
};

/// Borrow interleaved pixels for reading.
using View = BasicView<const std::byte>;

/// Borrow interleaved pixels for writing.
using Writable = BasicView<std::byte>;

/// Validate disjoint envelopes and the dimensions permitted to change.
/// All image operations are out of place unless explicitly documented.
enum class Change : std::uint8_t { none, extent, format, type };

/// Check that the operation changes only the permitted image properties.
void check(View source, Writable dest, Change change = Change::none);

} // namespace didpix::img
