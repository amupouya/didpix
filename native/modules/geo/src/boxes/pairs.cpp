#include "detail.hpp"
#include <limits>

namespace didpix::geo {

void overlap_pairs(std::span<const XYXY> a, std::span<const XYXY> b, std::span<const BoxPair> pairs,
                   std::span<BoxOverlap> output) {
    box_detail::check_batch(pairs, output);
    box_detail::disjoint(a, output);
    box_detail::disjoint(b, output);
    // Validate on access so sparse requests never scan unreferenced boxes.
    for (std::size_t k = 0; k < pairs.size(); ++k) {
        const auto [i, j] = pairs[k];
        if (i >= a.size() || j >= b.size())
            throw std::out_of_range("Box pair index outside input");
        output[k] = overlap(a[i], b[j]);
    }
}

void overlap_block(std::span<const XYXY> a, std::span<const XYXY> b, std::span<BoxOverlap> output) {
    // Check the product before multiplication so every row offset fits in size_t.
    if ((!a.empty() && b.size() > std::numeric_limits<std::size_t>::max() / a.size()) ||
        output.size() != a.size() * b.size())
        throw std::invalid_argument("Output size does not match overlap block");
    if (output.empty())
        return;
    box_detail::disjoint(a, output);
    box_detail::disjoint(b, output);
    for (std::size_t i = 0; i < a.size(); ++i)
        overlap(a[i], b, output.subspan(i * b.size(), b.size()));
}
} // namespace didpix::geo
