#pragma once

#include <didpix/scene/attr.hpp>
#include <didpix/geo/grid.hpp>
#include <didpix/mask/components.hpp>
#include <functional>

namespace didpix::scene {

/// Borrow a sweep and its full-resolution row table. All poses must
/// end in the same frame. Use Attributes::where for the selection flags.
struct Sweep {
    std::span<const geo::Point3> points;
    std::reference_wrapper<const Attributes> attributes;
    geo::Pose pose;
    geo::Presence valid = {}, selected = {};
};

struct Point {
    geo::Point3 position;
    Ref ref;
    std::size_t sweep, row;

    /// Linear index in the supplied grid, zero for an unbounded scan.
    std::uint64_t voxel;
};

struct Counts {
    std::size_t kept = 0, missing = 0, nonfinite = 0, filtered = 0, outside = 0;
};

/// Emit borrowed blocks of at most 256 records, in sweep and row order.
/// An optional oriented grid bounds the half-open selection region.
/// Keep all input storage unchanged during callbacks.
[[nodiscard]] Counts scan(std::span<const Sweep> sweeps, const geo::Grid3 *region,
                          const std::function<void(std::span<const Point>)> &emit,
                          const std::stop_token &stop = {});

/// A sparse, deterministic voxel preview. Each group retains every
/// contributing point with its source ID. The first member is the display
/// representative, ordered by sensor, sample and original element ID.
class Preview {
public:
    Preview(std::span<const Sweep> sweeps, geo::Grid3 grid, std::size_t max_points,
            const std::stop_token &stop = {});
    [[nodiscard]] Counts counts() const noexcept { return counts_; }
    [[nodiscard]] std::size_t size() const noexcept { return groups_.size(); }
    [[nodiscard]] geo::Cell cell(std::size_t group) const;
    [[nodiscard]] std::span<const Point> members(std::size_t group) const &;
    std::span<const Point> members(std::size_t) const && = delete;

    /// Components in occupied voxel space. Query a group's label at cell(group).
    [[nodiscard]] mask::Labels clusters(mask::Connectivity connectivity, mask::LabelBudget budget,
                                        const std::stop_token &stop = {}) const;

private:
    geo::Grid3 grid_;
    Counts counts_;
    std::vector<std::size_t> groups_;
    std::vector<Point> points_;
};

} // namespace didpix::scene
