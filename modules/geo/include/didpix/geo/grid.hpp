#pragma once

/// @file
/// @brief Bidirectional indexing of oriented voxel grids and physical slices.

#include <cstdint>
#include <didpix/geo/frames.hpp>

namespace didpix::geo {

struct Cell {
    std::uint32_t x, y, z;
    bool operator==(const Cell &) const = default;
};

/// Select the grid axis held constant when taking a section.
enum class Axis : std::uint8_t { x, y, z };

/// An index-aligned slice. Origin is the first cell center. Steps include physical spacing.
struct Section {
    Point3 origin;
    Vec3 column, row;
    std::uint32_t width, height;
};

/// Oriented regular lattice in one physical frame. The origin is a corner,
/// spacing is strictly positive and the orientation maps local axes to world.
/// Cell intervals are half-open in computed index coordinates, with no epsilon.
class Grid3 {
public:
    /// The origin locates the outer corner of cell (0, 0, 0).
    Grid3(Cell shape, Point3 origin, Vec3 spacing, Rotation orientation = {});

    [[nodiscard]] Cell shape() const noexcept { return shape_; }

    [[nodiscard]] Vec3 spacing() const noexcept { return spacing_; }

    [[nodiscard]] std::uint64_t size() const noexcept { return count_; }

    /// Continuous coordinates in either direction, including outside the volume.
    [[nodiscard]] Point3 local(Point3 world) const;

    /// Map continuous index coordinates to the physical frame without clipping.
    [[nodiscard]] Point3 world(Point3 index) const;

    /// Return the physical position at the half-cell offset along every axis.
    [[nodiscard]] Point3 center(Cell c) const;

    /// Return no cell for a point outside the half-open grid.
    [[nodiscard]] std::optional<Cell> locate(Point3 p) const;

    /// Preserve one optional cell per input point in input order.
    void locate(std::span<const Point3> input, std::span<std::optional<Cell>> output) const;

    /// X is the fastest axis. Invalid discrete indices throw std::out_of_range.
    [[nodiscard]] std::uint64_t linear(Cell c) const;

    /// Decode an X-fastest linear index into discrete coordinates.
    [[nodiscard]] Cell cell(std::uint64_t linear) const;

    /// Column and row axes are the remaining axes in X,Y,Z order.
    [[nodiscard]] Section section(Axis axis, std::uint32_t index) const;

private:
    Cell shape_;
    Point3 origin_;
    Vec3 spacing_;
    Rotation rotation_, back_;
    std::uint64_t count_;
};

} // namespace didpix::geo
