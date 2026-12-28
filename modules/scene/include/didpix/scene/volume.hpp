#pragma once

#include <didpix/scene/sensor.hpp>
#include <didpix/geo/grid.hpp>
#include <didpix/mask/runs.hpp>
#include <didpix/tensor/view.hpp>

namespace didpix::scene {

enum class State : std::uint8_t { unknown, free, occupied };

struct Occupancy {
    mask::Runs known, occupied;
};

struct Section {
    geo::Section geometry;
    std::optional<tensor::View> values;
};

enum class Sampling : std::uint8_t { nearest, linear };

/// Own grid and sparse occupancy. Borrow an optional [Z,Y,X] or [Z,Y,X,C]
/// tensor. The sensor sample and grid.linear(cell) identify source data.
/// An omitted occupancy map says nothing about free space. If supplied,
/// its known set also gates numeric sampling.
class Volume {
public:
    Volume(Source source, geo::Frame frame, geo::Grid3 grid, std::optional<tensor::View> values,
           std::optional<Occupancy> occupancy = {});
    [[nodiscard]] Source source() const noexcept { return source_; }
    [[nodiscard]] geo::Frame frame() const noexcept { return frame_; }
    [[nodiscard]] const geo::Grid3 &grid() const & noexcept { return grid_; }
    const geo::Grid3 &grid() const && = delete;

    [[nodiscard]] const std::optional<Occupancy> &occupancy() const & noexcept {
        return occupancy_;
    }
    const std::optional<Occupancy> &occupancy() const && = delete;
    [[nodiscard]] State state(geo::Cell cell) const;

    /// A physical section and a zero-copy tensor slice in row, column order.
    [[nodiscard]] Section section(geo::Axis axis, std::uint32_t index) const;

    /// Expand only one requested occupancy plane into row-major output.
    void states(geo::Axis axis, std::uint32_t index, std::span<State> out,
                const std::stop_token &stop = {}) const;

    /// Sample world positions in the volume frame. Trilinear interpolation
    /// uses cell centers and clamps at the outer half cells. Out-of-grid,
    /// unknown and nonfinite contributing samples return no value.
    void sample(std::span<const geo::Point3> points, std::size_t channel, Sampling method,
                std::span<std::optional<double>> out, const std::stop_token &stop = {}) const;

private:
    Source source_;
    geo::Frame frame_;
    geo::Grid3 grid_;
    std::optional<tensor::View> values_;
    std::optional<Occupancy> occupancy_;
};

} // namespace didpix::scene
