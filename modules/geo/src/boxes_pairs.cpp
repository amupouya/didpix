#include "boxes_ops.hpp"

namespace didpix::geo {

void overlap_pairs(std::span<const XYXY> a, std::span<const XYXY> b, std::span<const BoxPair> pairs,
                   std::span<BoxOverlap> output) {
    box_detail::check_batch(pairs, output);
    box_detail::disjoint(a, output);
    box_detail::disjoint(b, output);
    // Validate on access so sparse requests never scan unreferenced boxes.
    for (std::size_t k = 0; k < pairs.size(); ++k) {
        const auto [i, j] = pairs[k];
        if (i >= a.size() || j >= b.size()) {
            throw std::out_of_range("Box pair index outside input");
        }
        output[k] = overlap(a[i], b[j]);
    }
}

} // namespace didpix::geo
