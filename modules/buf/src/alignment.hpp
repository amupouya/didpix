#pragma once

#include <bit>
#include <cstddef>
#include <stdexcept>

namespace didpix::buf::detail {

// Validate before arithmetic or std::align, including for an empty request.
inline void check_alignment(std::size_t alignment) {
    if (!std::has_single_bit(alignment)) {
        throw std::invalid_argument("Alignment must be a nonzero power of two");
    }
}

} // namespace didpix::buf::detail
