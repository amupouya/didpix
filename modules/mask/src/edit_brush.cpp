#include <didpix/mask/edit.hpp>
#include <algorithm>
#include <cmath>
#include <tuple>

namespace didpix::mask {

namespace {

struct Range {
    std::uint32_t first, end;
};

Range clip(std::uint32_t c, std::uint32_t r, std::uint32_t n) {
    return {c > r ? c - r : 0,
            static_cast<std::uint32_t>(std::min<std::uint64_t>(n, std::uint64_t{c} + r + 1))};
}

std::uint64_t square(std::uint32_t a, std::uint32_t b) {
    auto d = a > b ? a - b : b - a;
    return std::uint64_t{d} * d;
}

// Rounding a large integer to double can cross a square boundary. Correct
// that last bit with integer products before including a boundary cell.
std::uint32_t radius(std::uint64_t d) {
    auto r = static_cast<std::uint64_t>(std::sqrt(static_cast<double>(d)));
    if (r > UINT32_MAX || r * r > d) {
        --r;
    }
    if (r < UINT32_MAX && (r + 1) * (r + 1) <= d) {
        ++r;
    }
    return static_cast<std::uint32_t>(r);
}

// A slice covers one contiguous range of scanlines. Counting those ranges
// first lets us scatter into the final buffer without sorting across rows.
template <class Visit>
void slices(Shape s, std::span<const Stamp> stamps, Brush kind, bool validate, Visit visit) {
    for (const auto &[p, r] : stamps) {
        if (validate) {
            check_cell(s, p);
        }
        const auto zs = clip(p.z, kind == Brush::disk ? 0 : r, s.depth);
        for (auto z = zs.first; z < zs.end; ++z) {
            const auto d = std::uint64_t{r} * r - square(p.z, z);
            visit(p, z, d, clip(p.y, radius(d), s.height));
        }
    }
}

std::size_t offsets(Shape s, std::span<const Stamp> stamps, Brush kind, std::size_t limit,
                    std::span<std::size_t> cursor, const std::stop_token &stop) {
    std::size_t count = 0;
    slices(s, stamps, kind, true, [&](Cell, unsigned z, auto, Range ys) {
        checkpoint(stop);
        if (ys.end - ys.first > limit - count) {
            throw std::length_error("Brush row budget exhausted");
        }
        count += ys.end - ys.first;
        for (auto y = ys.first; y < ys.end; ++y) {
            ++cursor[z * s.height + y];
        }
    });
    std::size_t start = 0;
    for (auto &offset : cursor) {
        const auto length = offset;
        offset = start;
        start += length;
    }
    return count;
}

void order(std::vector<Run> &rows, std::span<const std::size_t> cursor,
           const std::stop_token &stop) {
    if (!cursor.empty()) {
        // After filling, each cursor points one past the last interval on its row.
        auto first = rows.begin();
        for (auto end : cursor) {
            checkpoint(stop);
            const auto last = rows.begin() + static_cast<std::ptrdiff_t>(end);
            auto less = [](Run a, Run b) { return a.x0 < b.x0; };
            if (!std::is_sorted(first, last, less)) {
                std::sort(first, last, less);
            }
            first = last;
        }
    } else {
        auto less = [](Run a, Run b) {
            return std::tie(a.z, a.y, a.x0) < std::tie(b.z, b.y, b.x0);
        };
        if (!std::is_sorted(rows.begin(), rows.end(), less)) {
            std::sort(rows.begin(), rows.end(), less);
        }
    }
}

std::vector<Run> rasterize(Shape s, std::span<const Stamp> stamps, Brush kind, std::size_t limit,
                           const std::stop_token &stop) {
    const auto lines = std::uint64_t{s.height} * s.depth;
    // Keep sparse volumes sparse. At most one cursor per stamp and 8 MiB
    // of scratch on 64-bit hosts, regardless of the image dimensions.
    const bool bucket = lines && lines <= stamps.size() && lines <= (1u << 20);
    std::vector<std::size_t> cursor(bucket ? static_cast<std::size_t>(lines) : 0);
    std::vector<Run> rows;
    if (bucket) {
        rows.resize(offsets(s, stamps, kind, limit, cursor, stop));
    }
    slices(s, stamps, kind, !bucket, [&](Cell p, unsigned z, std::uint64_t d, Range ys) {
        for (auto y = ys.first; y < ys.end; ++y) {
            checkpoint(stop);
            const auto xs = clip(p.x, radius(d - square(p.y, y)), s.width);
            const Run row{z, y, xs.first, xs.end};
            if (bucket) {
                rows[cursor[z * s.height + y]++] = row;
            } else {
                if (rows.size() == limit) {
                    throw std::length_error("Brush row budget exhausted");
                }
                rows.push_back(row);
            }
        }
    });
    order(rows, cursor, stop);
    return rows;
}

} // namespace

Runs brush(Shape s, std::span<const Stamp> stamps, Brush kind, std::size_t max_rows,
           const std::stop_token &stop) {
    (void)cells(s);
    checkpoint(stop);
    if (kind != Brush::disk && kind != Brush::sphere) {
        throw std::invalid_argument("Invalid brush");
    }
    auto rows = rasterize(s, stamps, kind, max_rows, stop);
    std::size_t n = 0;
    std::size_t processed = 0;
    for (auto r : rows) {
        if ((processed++ & 4095u) == 0) {
            checkpoint(stop);
        }
        if (n && r.z == rows[n - 1].z && r.y == rows[n - 1].y && r.x0 <= rows[n - 1].x1) {
            rows[n - 1].x1 = std::max(r.x1, rows[n - 1].x1);
        } else {
            rows[n++] = r;
        }
    }
    rows.resize(n);
    checkpoint(stop);
    return Runs(s, std::move(rows));
}

} // namespace didpix::mask
