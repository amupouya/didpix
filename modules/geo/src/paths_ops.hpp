#pragma once

#include <didpix/geo/paths.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::geo::path_detail {

template <class Segment>
void check_segment(Segment s) {
    require_finite(s.a);
    require_finite(s.b);
}

// Validate every input span before writing the first result so a late length or alias error
// cannot expose a partial batch.
template <class Out, class Op, class... In>
void aligned(std::span<Out> out, Op op, std::span<const In>... inputs) {
    (buf::check_batch(inputs, out), ...);
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = op(inputs[i]...);
    }
}

} // namespace didpix::geo::path_detail
