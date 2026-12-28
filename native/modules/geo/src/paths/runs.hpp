#pragma once
#include "detail.hpp"
#include <type_traits>

namespace didpix::geo::path_detail {
template <class Point>
using SegmentFor = std::conditional_t<std::is_same_v<Point, Point2>, Segment2, Segment3>;

template <class Point, class Out>
void check_output(std::span<const Point> input, Presence mask, std::span<Out> output) {
    detail::check_batch(input, output);
    detail::disjoint(mask, output);
}

// Emit maximal present runs as half-open ranges in original index space.
template <class Point, class Run, class Gap>
void runs(std::span<const Point> path, Presence mask, Run run, Gap gap) {
    detail::check_mask(mask, path.size());
    std::size_t begin = 0;
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (detail::present(mask, i)) {
            require_finite(path[i]);
            continue;
        }
        if (begin < i)
            run(begin, i);
        gap(i);
        begin = i + 1;
    }
    if (begin < path.size())
        run(begin, path.size());
}
} // namespace didpix::geo::path_detail
