#include <didpix/io/range.hpp>
#include <limits>
#include <stdexcept>

namespace didpix::io {

// Prove that the exclusive end fits once so subranges can safely use offsets relative to this
// range.
Range::Range(std::uint64_t offset, std::uint64_t length) : offset_(offset), size_(length) {
    if (length > std::numeric_limits<std::uint64_t>::max() - offset) {
        throw std::overflow_error("Byte range end overflow");
    }
}

Range Range::sub(std::uint64_t offset, std::uint64_t length) const {
    if (offset > size_ || length > size_ - offset) {
        throw std::out_of_range("Byte range outside source");
    }
    return {offset_ + offset, length};
}

std::size_t Range::count(std::size_t limit) const {
    if (size_ > limit) {
        throw std::length_error("Byte range exceeds budget");
    }
    return static_cast<std::size_t>(size_);
}

std::uint64_t position(std::uint64_t size, std::uint64_t current, std::int64_t delta,
                       Origin origin) {
    if (current > size) {
        throw std::out_of_range("Invalid initial position");
    }
    std::uint64_t base;
    switch (origin) {
    case Origin::begin:
        base = 0;
        break;
    case Origin::current:
        base = current;
        break;
    case Origin::end:
        base = size;
        break;
    default:
        throw std::invalid_argument("Unknown seek origin");
    }
    if (delta < 0) {
        const auto distance = std::uint64_t{0} - static_cast<std::uint64_t>(delta);
        if (distance > base) {
            throw std::out_of_range("Seek before start");
        }
        return base - distance;
    }
    const auto distance = static_cast<std::uint64_t>(delta);
    if (distance > size - base) {
        throw std::out_of_range("Seek past end");
    }
    return base + distance;
}

} // namespace didpix::io
