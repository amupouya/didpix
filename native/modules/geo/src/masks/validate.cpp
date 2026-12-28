#include "detail.hpp"

#include <algorithm>

namespace didpix::geo {
MaskIssue validate(MaskView mask) {
    const auto total = mask_detail::pixels(mask_detail::size_of(mask));
    if (const auto *dense = std::get_if<Mask>(&mask)) {
        if (dense->pixels.size() != total)
            return MaskIssue::size_mismatch;
        if (std::any_of(dense->pixels.begin(), dense->pixels.end(), [](auto p) { return p > 1; }))
            return MaskIssue::nonbinary;
    } else {
        const auto counts = std::get<RLE>(mask).counts;
        if (!total && !counts.empty())
            return MaskIssue::size_mismatch;
        auto remaining = total;
        for (std::size_t i = 0; i < counts.size(); ++i) {
            if (i && !counts[i])
                return MaskIssue::zero_run;
            // Subtract from the budget instead of summing untrusted lengths.
            if (counts[i] > remaining)
                return MaskIssue::size_mismatch;
            remaining -= counts[i];
        }
        if (remaining)
            return MaskIssue::size_mismatch;
    }
    return MaskIssue::none;
}
} // namespace didpix::geo
