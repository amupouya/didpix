#include "detail.hpp"

#include "runs.hpp"

#include <limits>

namespace didpix::geo {
namespace {
using namespace mask_detail;

// Inputs are valid and share dimensions. Dense pairs use a single reduction,
// while the other combinations advance by the shorter remaining run.
MaskOverlap score(MaskView a, MaskView b) {
    std::uint64_t shared = 0, total = 0;
    const auto *left = std::get_if<Mask>(&a);
    const auto *right = std::get_if<Mask>(&b);
    if (left && right) {
        for (std::size_t i = 0; i < left->pixels.size(); ++i) {
            shared += left->pixels[i] & right->pixels[i];
            total += left->pixels[i] | right->pixels[i];
        }
    } else {
        merge(a, b, [&](bool x, bool y, std::uint64_t n) {
            if (x && y)
                shared += n;
            if (x || y)
                total += n;
        });
    }
    if (!total)
        return {0, 0, std::nullopt, std::nullopt};
    // |A| + |B| = union + intersection. Convert before the addition can overflow.
    const double common = static_cast<double>(shared), all = static_cast<double>(total);
    return {shared, total, common / all, 2 * common / (all + common)};
}

void check_row(MaskView reference, std::span<const MaskView> masks, std::span<MaskOverlap> output) {
    for (auto mask : masks) {
        same_grid(reference, mask);
        check_storage(mask, output);
        require_valid(mask);
    }
}

void row(MaskView reference, std::span<const MaskView> masks, std::span<MaskOverlap> output) {
    for (std::size_t i = 0; i < masks.size(); ++i)
        output[i] = score(reference, masks[i]);
}
} // namespace

MaskOverlap overlap(MaskView a, MaskView b) {
    same_grid(a, b);
    require_valid(a);
    require_valid(b);
    return score(a, b);
}

void overlap(std::span<const MaskView> a, std::span<const MaskView> b,
             std::span<MaskOverlap> output) {
    detail::check_batch(a, output);
    detail::check_batch(b, output);
    for (std::size_t i = 0; i < a.size(); ++i) {
        check_storage(a[i], output);
        check_storage(b[i], output);
    }
    for (std::size_t i = 0; i < a.size(); ++i)
        output[i] = overlap(a[i], b[i]);
}

void overlap(MaskView reference, std::span<const MaskView> candidates,
             std::span<MaskOverlap> output) {
    detail::check_batch(candidates, output);
    check_storage(reference, output);
    require_valid(reference);
    check_row(reference, candidates, output);
    row(reference, candidates, output);
}

void overlap_pairs(std::span<const MaskView> a, std::span<const MaskView> b,
                   std::span<const BoxPair> pairs, std::span<MaskOverlap> output) {
    detail::check_batch(pairs, output);
    detail::disjoint(a, output);
    detail::disjoint(b, output);
    for (const auto &[i, j] : pairs) {
        if (i >= a.size() || j >= b.size())
            throw std::out_of_range("Mask pair index outside input");
        check_storage(a[i], output);
        check_storage(b[j], output);
    }
    for (std::size_t k = 0; k < pairs.size(); ++k) {
        const auto [i, j] = pairs[k];
        output[k] = overlap(a[i], b[j]);
    }
}

void overlap_block(std::span<const MaskView> a, std::span<const MaskView> b,
                   std::span<MaskOverlap> output) {
    if ((!a.empty() && b.size() > std::numeric_limits<std::size_t>::max() / a.size()) ||
        output.size() != a.size() * b.size())
        throw std::invalid_argument("Output size does not match mask overlap block");
    if (output.empty())
        return;
    detail::disjoint(a, output);
    detail::disjoint(b, output);
    // Inspect each mask once per block, before any output can alias its pixels.
    check_row(a.front(), a, output);
    check_row(a.front(), b, output);
    for (std::size_t i = 0; i < a.size(); ++i)
        row(a[i], b, output.subspan(i * b.size(), b.size()));
}
} // namespace didpix::geo
