#pragma once

/// @file
/// @brief Qualified coordinate paths, temporal witnesses and sparse element provenance.

#include <didpix/geo/boxes.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/maps.hpp>
#include <compare>
#include <stop_token>
#include <vector>

namespace didpix::pipe {

/// Resource identity includes the version that supplied the observation.
struct Origin {
    std::uint64_t source, revision;
    auto operator<=>(const Origin &) const = default;
};

struct Element {
    Origin origin;
    std::uint64_t id;
    auto operator<=>(const Element &) const = default;
};

struct Tick {
    std::uint64_t clock;
    std::int64_t value;
    bool operator==(const Tick &) const = default;
};

/// Missing observations have no result tick. Equal times need not mean equal IDs.
struct TimeLink {
    Element observation;
    Tick source;
    std::optional<Tick> result;
};

/// Follow one observation across clocks. A missing stage result terminates
/// correspondence. A later stage cannot restore a dropped observation.
[[nodiscard]] std::optional<Tick> follow(Element observation, Tick start,
                                         std::span<const TimeLink> path);

enum class Loss : std::uint8_t { none, crop, resample, occlusion, quantization, dropout };

/// Mapping between continuous pixel edges. Support rectangles are half-open.
/// A support rectangle describes real samples, excluding synthetic borders.
struct Placement {
    geo::Extent2 input, output;
    geo::Map2 map;
    std::optional<geo::XYXY> source = {}, target = {};
    Loss loss = Loss::none;
};

/// Crop an integral window wholly inside the source frame.
[[nodiscard]] Placement crop_map(geo::Extent2 input, geo::Extent2 output, std::uint32_t left,
                                 std::uint32_t top);

/// Keep the exact rounded placement used by the pixel backend.
[[nodiscard]] Placement padded_map(geo::Extent2 input, geo::Extent2 output,
                                   const geo::Padding &placement);

struct MapStep {
    std::uint64_t stage;
    Placement placement;
};

/// Stage-local bounds remain necessary even when the composite is an identity.
/// Point queries return no value at a horizon or outside any intermediate support.
class Path {
public:
    Path(Origin origin, geo::Extent2 frame, std::vector<MapStep> steps, std::stop_token stop = {});

    [[nodiscard]] Origin origin() const noexcept { return origin_; }

    [[nodiscard]] geo::Extent2 input() const noexcept { return input_; }

    [[nodiscard]] geo::Extent2 output() const noexcept { return output_; }

    [[nodiscard]] const geo::Map2 &combined() const & noexcept { return map_; }

    const geo::Map2 &combined() const && = delete;

    [[nodiscard]] std::span<const MapStep> steps() const & noexcept { return steps_; }

    std::span<const MapStep> steps() const && = delete;

    /// Map a supported source location, respecting every crop and projection.
    [[nodiscard]] std::optional<geo::Point2> forward(geo::Point2 point) const;

    /// Recover a source coordinate only. This cannot reconstruct discarded pixels.
    [[nodiscard]] std::optional<geo::Point2> backward(geo::Point2 point) const;

    /// False if any stage declares a loss or restricts source coverage.
    [[nodiscard]] bool lossless() const noexcept { return lossless_; }

private:
    Origin origin_;
    geo::Extent2 input_, output_;
    std::vector<MapStep> steps_;
    std::vector<geo::Map2> inverse_;
    geo::Map2 map_;
    bool lossless_ = true;
};

/// A versioned rigid chain retains each intermediate frame and calibration.
struct PoseStep {
    std::uint64_t stage;
    Origin calibration;
    geo::Pose pose;
};

/// Check exact frame continuity, units and handedness in application order.
[[nodiscard]] geo::Pose compose(geo::Frame source, std::span<const PoseStep> steps,
                                std::stop_token stop = {});

struct Contribution {
    Element result, source;
};

/// Store only observed links. A derived representative may have several contributors.
/// Query results borrow this table and preserve contribution order within each result.
class Correspondence {
public:
    explicit Correspondence(std::span<const Contribution> links, std::size_t limit = 1u << 24,
                            std::stop_token stop = {});

    /// Empty means there is no recorded source, never an inferred identity.
    [[nodiscard]] std::span<const Element> sources(Element result) const &;
    std::span<const Element> sources(Element) const && = delete;

private:
    struct Group {
        Element result;
        std::size_t first, count;
    };

    std::vector<Group> groups_;
    std::vector<Element> sources_;
};

} // namespace didpix::pipe
