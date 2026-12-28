#pragma once
#include "detail.hpp"

#include <algorithm>
#include <utility>

namespace didpix::geo::mask_detail {

// Walk a validated stream. A run can be consumed in pieces when the other
// input changes value or when the output window ends in the middle of a run.
class Cursor {
    MaskView source;
    std::size_t next = 0;
    void advance() {
        if (const auto *m = std::get_if<Mask>(&source)) {
            const auto data = m->pixels;
            if (next == data.size())
                return;
            const auto start = next;
            value = data[next++];
            while (next < data.size() && data[next] == value)
                ++next;
            left = next - start;
        } else {
            const auto counts = std::get<RLE>(source).counts;
            if (next == counts.size())
                return;
            value = next % 2 != 0;
            left = counts[next++];
        }
    }

  public:
    bool value = false;
    std::uint64_t left = 0;

    explicit Cursor(MaskView mask) : source(mask) {
        advance();
        if (!left)
            advance(); // Skip a leading zero background count.
    }

    void consume(std::uint64_t count) {
        left -= count;
        if (!left)
            advance();
    }
};

// Coalesce equal output runs. Only a foreground start needs a zero count.
class Writer {
    Counts counts;
    std::size_t limit;
    void push(std::uint64_t n) {
        if (counts.size() == limit)
            throw std::length_error("Mask count limit exceeded");
        counts.push_back(n);
    }

  public:
    explicit Writer(std::size_t max_counts) : limit(max_counts) {}
    void append(bool value, std::uint64_t n) {
        if (counts.empty() && value)
            push(0);
        const bool next_value = counts.size() % 2 != 0;
        if (next_value == value)
            push(n);
        else
            counts.back() += n;
    }
    Counts finish() { return std::move(counts); }
};

template <class Visit> void scan(MaskView mask, Visit visit) {
    std::uint64_t start = 0;
    for (Cursor cursor(mask); cursor.left;) {
        const auto n = cursor.left;
        visit(start, n, cursor.value);
        start += n;
        cursor.consume(n);
    }
}

inline void same_grid(MaskView a, MaskView b) {
    if (size_of(a) != size_of(b))
        throw std::invalid_argument("Mask dimensions must match");
}

// Both inputs have already been validated against the same grid. Each step
// reaches at least one run boundary, even when the count streams differ.
template <class Visit> void merge(MaskView a, MaskView b, Visit visit) {
    Cursor left(a), right(b);
    while (left.left) {
        const auto n = std::min(left.left, right.left);
        visit(left.value, right.value, n);
        left.consume(n);
        right.consume(n);
    }
}
} // namespace didpix::geo::mask_detail
