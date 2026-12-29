#include "rle_wire.hpp"

namespace didpix::fmt::rle {

using detail::limit;

Info inspect(std::span<const uint64_t> counts, mask::Shape shape, const Limits &limits) {
    return detail::scan(counts, shape, limits, [](auto, auto, auto) {});
}

Info inspect(std::string_view text, mask::Shape shape, const Limits &limits) {
    return detail::scan(text, shape, limits, [](auto, auto, auto) {});
}

Counts unpack(std::string_view text, mask::Shape shape, const Limits &limits) {
    Counts out;
    detail::scan(text, shape, limits, [&](size_t i, uint64_t, uint64_t n) {
        limit(i >= limits.bytes / sizeof(uint64_t));
        out.push_back(n);
    });
    return out;
}

std::string pack(std::span<const uint64_t> counts, mask::Shape shape, const Limits &limits) {
    std::string out;
    detail::scan(counts, shape, limits, [&](size_t i, uint64_t, uint64_t n) {
        if (n > UINT32_MAX) {
            throw std::range_error("Compressed count exceeds uint32");
        }
        int64_t delta = static_cast<int64_t>(n);

        // COCO deltas start at the fourth count and reference the preceding run of the same
        // parity. The first three counts are absolute.
        if (i >= 3) {
            delta -= static_cast<int64_t>(counts[i - 2]);
        }
        for (;;) {
            unsigned low = static_cast<unsigned>(delta) & 31;
            delta >>= 5;
            bool more = delta != ((low & 16) ? -1 : 0);
            limit(out.size() >= limits.bytes);
            out.push_back(static_cast<char>(48 + low + (more ? 32 : 0)));
            if (!more) {
                break;
            }
        }
    });
    return out;
}

} // namespace didpix::fmt::rle
