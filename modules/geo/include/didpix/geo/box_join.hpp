#pragma once

/// @file Batched sparse box intersections.

#include <didpix/geo/boxes.hpp>
#include <functional>
#include <stop_token>

namespace didpix::geo {

struct ScoredPair {
    BoxPair pair;
    double iou;
};

/// Visit each positive-IoU pair once, in unspecified order, using linear scratch.
/// The delivered span is borrowed for the duration of one callback.
/// Both spans must remain immutable until return. Exceptions or cancellation
/// can interrupt delivery. Empty products do not inspect either input.
void visit_overlaps(std::span<const XYXY> left, std::span<const XYXY> right,
                    const std::function<void(std::span<const ScoredPair>)> &emit,
                    std::stop_token stop = {});

} // namespace didpix::geo
