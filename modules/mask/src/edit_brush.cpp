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

} // namespace

Runs brush(Shape s, std::span<const Stamp> stamps, Brush kind, std::size_t max_rows,
           const std::stop_token &stop) {
    (void)cells(s);
    checkpoint(stop);
    if (kind != Brush::disk && kind != Brush::sphere) {
        throw std::invalid_argument("Invalid brush");
    }
    std::vector<Run> rows;
    for (const auto &[p, r] : stamps) {
        check_cell(s, p);
        const auto slices = clip(p.z, kind == Brush::disk ? 0 : r, s.depth);
        for (auto z = slices.first; z < slices.end; ++z) {
            auto d = std::uint64_t{r} * r - square(p.z, z);
            auto ys = clip(p.y, radius(d), s.height);
            for (auto y = ys.first; y < ys.end; ++y) {
                checkpoint(stop);
                if (rows.size() == max_rows) {
                    throw std::length_error("Brush row budget exhausted");
                }
                const auto xs = clip(p.x, radius(d - square(p.y, y)), s.width);
                rows.push_back({z, y, xs.first, xs.end});
            }
        }
    }
    // Sort once for a whole gesture. Repeated stamps can overlap or touch.
    auto less = [](Run a, Run b) { return std::tie(a.z, a.y, a.x0) < std::tie(b.z, b.y, b.x0); };
    if (!std::is_sorted(rows.begin(), rows.end(), less)) {
        std::sort(rows.begin(), rows.end(), less);
    }
    std::size_t n = 0;
    for (auto r : rows) {
        if ((n & 4095u) == 0) {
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
