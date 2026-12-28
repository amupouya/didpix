#pragma once

#include <didpix/geo/boxes.hpp>

#include <algorithm>
#include <cmath>
#include <functional>
#include <numeric>
#include <stdexcept>

namespace didpix::geo::box_detail {

inline BoxIssue issue(XYXY b) {
    if (!std::isfinite(b.x1) || !std::isfinite(b.y1) || !std::isfinite(b.x2) ||
        !std::isfinite(b.y2))
        return BoxIssue::nonfinite;
    return b.x1 < b.x2 && b.y1 < b.y2 ? BoxIssue::none : BoxIssue::invalid_extent;
}

inline BoxIssue issue(XYWH b) {
    if (!std::isfinite(b.x) || !std::isfinite(b.y) || !std::isfinite(b.w) || !std::isfinite(b.h))
        return BoxIssue::nonfinite;
    return b.w > 0 && b.h > 0 ? BoxIssue::none : BoxIssue::invalid_extent;
}

// In either size-based format the anchor only needs to be finite.
inline BoxIssue issue(CXCYWH b) { return issue(XYWH{b.cx, b.cy, b.w, b.h}); }

inline XYXY edges(XYWH b) { return {b.x, b.y, b.x + b.w, b.y + b.h}; }
inline XYXY edges(CXCYWH b) {
    const double dx = b.w / 2, dy = b.h / 2;
    return {b.cx - dx, b.cy - dy, b.cx + dx, b.cy + dy};
}

inline CXCYWH centered(XYXY b) {
    // Adding two large, same-sign endpoints can overflow before division.
    return {std::midpoint(b.x1, b.x2), std::midpoint(b.y1, b.y2), b.x2 - b.x1, b.y2 - b.y1};
}
inline CXCYWH centered(XYWH b) { return {b.x + b.w / 2, b.y + b.h / 2, b.w, b.h}; }
inline CXCYWH centered(CXCYWH b) { return b; }

inline bool encloses(XYXY outer, XYXY inner) {
    return outer.x1 <= inner.x1 && outer.y1 <= inner.y1 && outer.x2 >= inner.x2 &&
           outer.y2 >= inner.y2;
}

// Compare the available space directly. Adding a tiny extent to a large
// coordinate can round the far edge back onto the window boundary.
inline bool encloses(XYXY outer, XYWH b) {
    return outer.x1 <= b.x && outer.y1 <= b.y && b.w <= outer.x2 - b.x && b.h <= outer.y2 - b.y;
}

inline bool encloses(XYXY outer, CXCYWH b) {
    // Doubling the clearance avoids rounding a subnormal half extent to zero.
    return b.w <= 2 * std::min(b.cx - outer.x1, outer.x2 - b.cx) &&
           b.h <= 2 * std::min(b.cy - outer.y1, outer.y2 - b.cy);
}

// Signed extents distinguish a gap from boundary contact.
inline XYXY common_bounds(XYXY a, XYXY b) {
    return {std::max(a.x1, b.x1), std::max(a.y1, b.y1), std::min(a.x2, b.x2), std::min(a.y2, b.y2)};
}

inline bool has_area(XYXY b) { return b.x1 < b.x2 && b.y1 < b.y2; }

inline double area(double width, double height) {
    // Both extents are positive here. A zero product signals underflow.
    const double result = width * height;
    if (!std::isfinite(result) || result == 0)
        throw std::range_error("Box area is not representable");
    return result;
}

template <class Box> void require_valid(Box b) {
    if (issue(b) != BoxIssue::none)
        throw std::invalid_argument("Boxes require finite coordinates and positive extents");
}

template <class In, class Out> void disjoint(std::span<const In> input, std::span<Out> output) {
    if (input.empty() || output.empty())
        return;
    // std::less orders pointers even across unrelated allocations. Strict
    // comparisons let adjacent half-open ranges share an endpoint.
    const std::less<const void *> before;
    if (before(input.data(), output.data() + output.size()) &&
        before(output.data(), input.data() + input.size()))
        throw std::invalid_argument("Input and output overlap");
}

template <class In, class Out> void check_batch(std::span<const In> input, std::span<Out> output) {
    if (input.size() != output.size())
        throw std::invalid_argument("Mismatched batch sizes");
    disjoint(input, output);
}

template <class In, class Out, class Transform>
void transform(std::span<const In> input, std::span<Out> output, Transform op) {
    check_batch(input, output);
    // Check both sides in one pass so malformed input and arithmetic loss
    // have distinct errors without a separate validation buffer.
    for (std::size_t i = 0; i < input.size(); ++i) {
        require_valid(input[i]);
        const auto result = op(input[i]);
        if (issue(result) != BoxIssue::none)
            throw std::range_error("Box cannot be represented in the requested coordinates");
        output[i] = result;
    }
}

} // namespace didpix::geo::box_detail
