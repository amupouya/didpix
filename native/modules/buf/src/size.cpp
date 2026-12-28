#include <didpix/buf/size.hpp>

#include <algorithm>
#include <bit>

namespace didpix::buf {

std::size_t elements(std::span<const std::size_t> shape) {
    // A later zero makes even a very large prefix irrelevant.
    if (std::ranges::find(shape, 0u) != shape.end())
        return 0;
    std::size_t count = 1;
    for (const auto extent : shape)
        count = mul(count, extent);
    return count;
}

std::size_t align_up(std::size_t offset, std::size_t alignment) {
    if (!std::has_single_bit(alignment))
        throw std::invalid_argument("Alignment must be a nonzero power of two");
    const auto remainder = offset % alignment;
    return remainder ? add(offset, alignment - remainder) : offset;
}

} // namespace didpix::buf
