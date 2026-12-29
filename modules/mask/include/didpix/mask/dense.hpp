#pragma once

/// @file
/// @brief Binary grid shapes, half-open windows and borrowed strided storage.

#include <didpix/buf/view.hpp>
#include <cstdint>
#include <stop_token>

namespace didpix::mask {

/// All dimensions count cells. A two-dimensional image has depth one.
/// Any zero extent denotes an empty grid. Products must fit uint64_t.
struct Shape {
    std::uint32_t width, height, depth = 1;
    bool operator==(const Shape &) const = default;
};

/// Discrete grid coordinates, with Z defaulting to the first plane.
struct Cell {
    std::uint32_t x, y, z = 0;
    bool operator==(const Cell &) const = default;
};

/// Half-open integer bounds on all three axes.
struct Window {
    Cell begin, end;
    bool operator==(const Window &) const = default;
};

/// Foreground on one scanline, in lexicographic (z,y,x0) order.
struct Run {
    std::uint32_t z, y, x0, x1;
    bool operator==(const Run &) const = default;
};

/// Compute the checked product of the three extents.
[[nodiscard]] std::uint64_t cells(Shape shape);

/// Select every cell, including all depth planes.
[[nodiscard]] Window full(Shape shape);

/// Construct a half-open rectangle on the first depth plane.
[[nodiscard]] Window rect(std::uint32_t x0, std::uint32_t y0, std::uint32_t x1, std::uint32_t y1);

/// Check ordering and containment before subtracting unsigned coordinates.
[[nodiscard]] Shape extent(Shape shape, Window window);

/// Reject a cell outside any of the three extents.
void check_cell(Shape shape, Cell cell);

/// Cancellation throws runtime_error. Output buffers may be partially written
/// after a data or cancellation error. Discard them on failure.
void checkpoint(const std::stop_token &stop);

/// Borrowed host bytes in [depth,height,width] order. Read-only broadcasts
/// and signed strides use the buf contract. Only 0 and 1 are binary values.
/// Keep storage live and unchanged throughout each read.
using Dense = buf::View<const std::uint8_t, 3>;

/// Borrow mutable binary cells with distinct writable locations.
using Writable = buf::View<std::uint8_t, 3>;

/// Interpret contiguous bytes in Z, Y, X order without copying.
[[nodiscard]] Dense dense(std::span<const std::uint8_t> bytes, Shape shape);

/// Bind a contiguous destination in Z, Y, X order.
[[nodiscard]] Writable writable(std::span<std::uint8_t> bytes, Shape shape);

/// Return the logical cell extent independently of the source strides.
[[nodiscard]] Shape shape(const Dense &input);

/// Return the logical cell extent of a writable destination.
[[nodiscard]] Shape shape(const Writable &output);

/// Test a single binary cell at logical coordinates.
[[nodiscard]] bool occupied(const Dense &input, Cell cell);

/// Check the logical cells for values outside the binary alphabet.
void validate(const Dense &input, const std::stop_token &stop = {});

/// Copy only the requested window. Destination shape must match exactly.
/// Overlapping storage envelopes are rejected even if overlap falls in padding.
void read(const Dense &input, Window window, const Writable &output,
          const std::stop_token &stop = {});

/// Traverse maximal foreground intervals without retaining the source or a
/// full run list. Emit receives absolute coordinates. Only window bytes are
/// inspected. Earlier emissions remain observable if a later row fails.
template <class Emit>
void scan(const Dense &input, Window window, Emit &&emit, const std::stop_token &stop = {}) {
    const auto size = extent(shape(input), window);
    checkpoint(stop);
    if (!cells(size)) {
        return;
    }
    const auto [lo, hi] = window;
    for (auto z = lo.z; z < hi.z; ++z) {
        for (auto y = lo.y; y < hi.y; ++y) {
            checkpoint(stop);
            const auto *row = &input.at({z, y, lo.x});
            const auto stride = input.strides()[2];
            std::uint32_t start = hi.x;
            for (auto x = lo.x; x < hi.x; ++x) {
                if ((x & 65535u) == 0) {
                    checkpoint(stop);
                }
                if (*row > 1) {
                    throw std::invalid_argument("Nonbinary mask byte");
                }
                if (*row) {
                    if (start == hi.x) {
                        start = x;
                    }
                } else if (start != hi.x) {
                    emit(Run{z, y, start, x});
                    start = hi.x;
                }
                if (x + 1 < hi.x) {
                    row += stride;
                }
            }
            if (start != hi.x) {
                emit(Run{z, y, start, hi.x});
            }
        }
    }
}

} // namespace didpix::mask
