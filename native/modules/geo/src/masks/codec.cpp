#include "detail.hpp"

#include "runs.hpp"

namespace didpix::geo {
Counts encode(Mask mask, std::size_t max_counts) {
    mask_detail::require_valid(mask);
    mask_detail::Writer writer(max_counts);
    mask_detail::scan(mask,
                      [&](std::uint64_t, std::uint64_t n, bool value) { writer.append(value, n); });
    return writer.finish();
}

void decode(RLE mask, std::span<std::uint8_t> output) {
    using namespace mask_detail;
    check_output(mask, output, pixels(mask.size));
    require_valid(mask);
    scan(mask, [&](std::uint64_t start, std::uint64_t n, bool value) {
        std::fill_n(output.data() + start, static_cast<std::size_t>(n), value);
    });
}

void decode(RLE mask, MaskWindow window, std::span<std::uint8_t> output) {
    using namespace mask_detail;
    const auto [x, y, w, h] = window;
    if (x > mask.size.width || w > mask.size.width - x || y > mask.size.height ||
        h > mask.size.height - y)
        throw std::invalid_argument("Window outside mask");
    check_output(mask, output, pixels({w, h}));
    require_valid(mask);
    if (output.empty())
        return;

    Cursor cursor(mask);
    std::uint64_t skip = std::uint64_t{y} * mask.size.width + x;
    auto *dst = output.data();
    for (std::uint32_t row = 0; row < h; ++row) {
        while (skip) {
            const auto n = std::min(skip, cursor.left);
            cursor.consume(n);
            skip -= n;
        }
        std::uint64_t remaining = w;
        while (remaining) {
            const auto n = std::min(remaining, cursor.left);
            dst = std::fill_n(dst, static_cast<std::size_t>(n), cursor.value);
            cursor.consume(n);
            remaining -= n;
        }
        skip = mask.size.width - w;
    }
}
} // namespace didpix::geo
