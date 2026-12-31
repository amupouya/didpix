#pragma once
/// @file Bounded, adjacent-frame proposals from one stream and one object class.
#include <didpix/geo/boxes.hpp>
#include <optional>
#include <stop_token>
#include <vector>

namespace didpix::predict {
/// Use one instance per stream and class. Input boxes must be in the same source space.
/// Only unique, reciprocal best overlaps can continue a track. The output follows input order.
/// IDs are local to the tracker, never annotation IDs or proof of object identity.
class Tracker {
public:
    explicit Tracker(double min_iou = 0.5, size_t max_boxes = 4096);
    /// A skipped or empty frame breaks continuity. A failed call does not advance state.
    [[nodiscard]] std::vector<uint64_t> update(uint64_t frame, std::span<const geo::XYXY> boxes,
                                               std::stop_token stop = {});
    /// Start a new time segment without recycling previously issued IDs.
    void cut() noexcept;

private:
    double min_iou_;
    size_t max_boxes_;
    uint64_t last_id_ = 0;
    std::optional<uint64_t> frame_;
    std::vector<geo::XYXY> previous_;
    std::vector<uint64_t> ids_;
};
} // namespace didpix::predict
