#include "detail.hpp"

#include "bands.hpp"

#include <algorithm>

namespace didpix::geo {
std::uint64_t area(MaskView mask) {
    mask_detail::require_valid(mask);
    if (const auto *dense = std::get_if<Mask>(&mask))
        return std::count(dense->pixels.begin(), dense->pixels.end(), 1);
    const auto counts = std::get<RLE>(mask).counts;
    std::uint64_t total = 0;
    for (std::size_t i = 1; i < counts.size(); i += 2)
        total += counts[i];
    return total;
}

MaskMetrics measure(MaskView mask) {
    mask_detail::require_valid(mask);
    MaskMetrics metrics{};
    mask_detail::bands(mask, [&](mask_detail::Band band) {
        metrics.area += band.area();
        const auto box = band.bounds();
        metrics.bounds = metrics.bounds ? enclosing(*metrics.bounds, box) : box;
    });
    return metrics;
}
std::optional<XYXY> bounds(MaskView mask) { return measure(mask).bounds; }
} // namespace didpix::geo
