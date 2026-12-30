#pragma once

/// @file
/// @brief Separate class, location, confidence and missing-object evidence.

#include <didpix/data/sample.hpp>
#include <didpix/eval/overlap.hpp>

namespace didpix::apps::review {

/// One pass over a single sample in continuous source coordinates.
/// Omit confidence for a human label. Confidence never acts as a vote.
struct Box {
    ann::ObjectKey object;
    ann::ClassId label;
    geo::XYXY bounds;
    std::optional<double> confidence = {};
};

struct Thresholds {
    double agree = .75, associate = .3, low_confidence = .5;
    std::size_t pairs = 1u << 22;
    bool operator==(const Thresholds &) const = default;
};

/// Validate finite, positive-area geometry and optional probability bounds.
void validate(const Box &box);
/// Check the relaxed and strict overlap cutoffs and low-confidence threshold.
void validate(Thresholds thresholds);

struct Difference {
    std::optional<Box> observed, reference;
    std::optional<double> overlap;
    bool category = false, geometry = false, low_confidence = false;

    [[nodiscard]] bool disputed() const noexcept {
        return !observed || !reference || category || geometry || low_confidence;
    }
};

struct Comparison {
    data::Ref sample;
    data::Version observed, reference;
    Thresholds thresholds;
    std::size_t pairs;
    std::vector<Difference> rows;
};

/// Match high-overlap same-class boxes first. Reconcile unmatched boxes
/// across classes with a lower association threshold and a shared pair cap.
/// An unmatched record is evidence for review, never a deletion instruction.
[[nodiscard]] Comparison match(data::Ref sample, data::Version observed, std::span<const Box> input,
                               data::Version reference, std::span<const Box> expected,
                               Thresholds thresholds = {}, data::Limits limits = {});

} // namespace didpix::apps::review
