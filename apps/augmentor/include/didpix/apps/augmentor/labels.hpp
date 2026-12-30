#pragma once

/// @file
/// @brief Trace authored attachments through actual image placements without applying a policy.

#include <didpix/apps/augmentor/image.hpp>
#include <didpix/pipe/labels.hpp>

namespace didpix::apps::augmentor {

/// Measurements before augmentation. Positions are normalized only when reporting.
struct Footprint {
    std::optional<double> area;
    std::optional<geo::Point2> center;
};

struct Event {
    data::Id stage;
    size_t row;
    bool lost;
    std::optional<double> visibility, size;
    std::optional<geo::XYXY> box;
};

struct Evidence {
    Source source;
    data::Version recipe;
    Seed seed;
    std::vector<Footprint> original;
    std::vector<pipe::Derived> rows;
    std::vector<Event> events;
};

/// One row per source attachment. Every event reports stage-local measurements.
/// The caller supplies labels from the image dataset and the matching skeleton.
[[nodiscard]] Evidence labels(const Image &image, std::span<const pipe::Label> input,
                              const ann::Skeleton *skeleton = nullptr,
                              pipe::LabelLimits limits = {}, size_t max_events = 1u << 20);

} // namespace didpix::apps::augmentor
