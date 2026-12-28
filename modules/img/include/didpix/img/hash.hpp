#pragma once

#include <didpix/img/view.hpp>
#include <bit>

namespace didpix::img {

using Hash = std::uint64_t;

/// Visual descriptors for gray u8, with row-major bits starting at bit 0.
/// These are similarity signals. Equality does not prove pixel identity.
/// Average hash compares 8x8 area samples to the arithmetic mean.
[[nodiscard]] Hash ahash(View gray);

/// Difference hash compares each of 8x8 samples to its right neighbor.
[[nodiscard]] Hash dhash(View gray);

/// 32x32 area samples, orthonormal DCT, top-left 8x8. DC is zeroed
/// before comparing coefficients strictly above their mean.
[[nodiscard]] Hash phash(View gray);

[[nodiscard]] constexpr int hamming(Hash a, Hash b) noexcept {
    return std::popcount(a ^ b);
}

} // namespace didpix::img
