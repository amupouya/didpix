#pragma once
#include "runs.hpp"

namespace didpix::geo::mask_detail {

// A foreground run occupies at most a partial first row, a block of complete
// rows and a partial last row. Keep the middle block intact on tall grids.
struct Band {
    std::uint32_t x1, y1, x2, y2;
    std::uint64_t area() const { return std::uint64_t{x2 - x1} * (y2 - y1); }
    XYXY bounds() const { return {double(x1), double(y1), double(x2), double(y2)}; }
};

template <class Emit> void bands(MaskView mask, Emit emit) {
    const auto width = size_of(mask).width;
    scan(mask, [&](std::uint64_t start, std::uint64_t n, bool value) {
        if (!value)
            return;
        const auto x = static_cast<std::uint32_t>(start % width);
        auto y = static_cast<std::uint32_t>(start / width);
        if (x) {
            const auto part = static_cast<std::uint32_t>(std::min<std::uint64_t>(width - x, n));
            emit(Band{x, y, x + part, y + 1});
            n -= part;
            ++y;
        }
        const auto rows = static_cast<std::uint32_t>(n / width);
        if (rows) {
            emit(Band{0, y, width, y + rows});
            y += rows;
        }
        const auto tail = static_cast<std::uint32_t>(n % width);
        if (tail)
            emit(Band{0, y, tail, y + 1});
    });
}
} // namespace didpix::geo::mask_detail
