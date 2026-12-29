#pragma once

#include <didpix/fmt/rle.hpp>
#include <stdexcept>

namespace didpix::fmt::rle::detail {

inline std::uint64_t area(mask::Shape shape) {
    if (!shape.width || !shape.height || shape.depth != 1) {
        throw std::invalid_argument("Expected nonempty planar RLE");
    }
    return mask::cells(shape);
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("RLE limit exceeded");
    }
}

/// A single checked pass supports inspection, decoding and serialization.
template <class Consume>
Info scan(std::span<const uint64_t> counts, mask::Shape shape, const Limits &limits,
          Consume consume) {
    mask::checkpoint(limits.stop);
    limit(counts.size() > limits.counts);
    Info info{area(shape), 0, counts.size()};
    uint64_t pos = 0;
    for (size_t i = 0; i < counts.size(); ++i) {
        if (!(i % 2048)) {
            mask::checkpoint(limits.stop);
        }
        auto n = counts[i];
        if ((i && !n) || n > info.pixels - pos) {
            throw std::invalid_argument("Invalid run length");
        }
        if (i % 2) {
            info.foreground += n;
        }
        consume(i, pos, n);
        pos += n;
    }
    if (pos != info.pixels) {
        throw std::invalid_argument("Incomplete RLE");
    }
    return info;
}

// COCO stores signed five-bit groups. Starting at the fourth count each
// value is a delta from the previous count of the same parity.
template <class Consume>
Info scan(std::string_view text, mask::Shape shape, const Limits &limits, Consume consume) {
    mask::checkpoint(limits.stop);
    limit(text.size() > limits.bytes);
    Info info{detail::area(shape), 0, 0};
    uint64_t remaining = info.pixels;
    int64_t previous[2]{};
    size_t cursor = 0;
    while (cursor < text.size()) {
        if (!(info.counts % 2048)) {
            mask::checkpoint(limits.stop);
        }
        limit(info.counts >= limits.counts);
        uint64_t value = 0;
        unsigned shift = 0, group = 0, prior = 0;
        do {
            if (cursor == text.size() || shift >= 35) {
                throw std::invalid_argument("Truncated or oversized COCO integer");
            }
            prior = group;
            auto ch = static_cast<unsigned char>(text[cursor++]);
            if (ch < 48 || ch > 111) {
                throw std::invalid_argument("Invalid COCO character");
            }
            group = ch - 48;
            value |= uint64_t(group & 31) << shift;
            shift += 5;
        } while (group & 32);
        if (shift > 5 && ((group == 0 && !(prior & 16)) || (group == 31 && (prior & 16)))) {
            throw std::invalid_argument("Redundant COCO group");
        }
        int64_t n = static_cast<int64_t>(value);
        if (group & 16) {
            n -= int64_t{1} << shift;
        }
        auto parity = info.counts % 2;
        if (info.counts >= 3) {
            n += previous[parity];
        }
        if (n < 0 || n > UINT32_MAX || (!n && info.counts) ||
            static_cast<uint64_t>(n) > remaining) {
            throw std::invalid_argument("Invalid COCO count");
        }
        previous[parity] = n;
        if (parity) {
            info.foreground += n;
        }
        consume(info.counts, info.pixels - remaining, static_cast<uint64_t>(n));
        remaining -= n;
        ++info.counts;
    }
    if (remaining) {
        throw std::invalid_argument("Incomplete COCO string");
    }
    return info;
}

} // namespace didpix::fmt::rle::detail
