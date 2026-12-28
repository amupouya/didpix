#pragma once
#include <didpix/geo/paths.hpp>
#include "common/point_checks.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::geo::path_detail {
long double turn(Point2 a, Point2 b, Point2 c);

using detail::require_finite;

template <class Segment> void check_segment(Segment s) {
    require_finite(s.a);
    require_finite(s.b);
}

template <class Out, class Op, class... In>
void aligned(std::span<Out> out, Op op, std::span<const In>... inputs) {
    (detail::check_batch(inputs, out), ...);
    for (std::size_t i = 0; i < out.size(); ++i)
        out[i] = op(inputs[i]...);
}
} // namespace didpix::geo::path_detail
