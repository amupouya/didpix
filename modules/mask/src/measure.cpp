#include <didpix/mask/measure.hpp>
#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

namespace didpix::mask {

void Moments::add(Run r) {
    if (r.x0 >= r.x1 || r.y == UINT32_MAX || r.z == UINT32_MAX) {
        throw std::invalid_argument("Invalid measured span");
    }
    const auto n = r.x1 - r.x0;
    if (n > UINT64_MAX - count_) {
        throw std::overflow_error("Mask count overflow");
    }
    const Cell lo{r.x0, r.y, r.z}, hi{r.x1, r.y + 1, r.z + 1};
    if (!count_) {
        box_ = {lo, hi};
    } else {
        auto &[a, b] = box_;
        a = {std::min(a.x, lo.x), std::min(a.y, lo.y), std::min(a.z, lo.z)};
        b = {std::max(b.x, hi.x), std::max(b.y, hi.y), std::max(b.z, hi.z)};
    }
    count_ += n;
    // The mean of all cell centers in [x0,x1) is (x0+x1)/2.
    x_ += (static_cast<long double>(r.x0) + r.x1) * .5L * n;
    y_ += (r.y + .5L) * n;
    z_ += (r.z + .5L) * n;
}

namespace {
Metrics finish(std::uint64_t count, Window box, long double x, long double y, long double z) {
    if (!count) {
        return {};
    }
    return {count, box, Center{double(x / count), double(y / count), double(z / count)}};
}
} // namespace

Metrics Moments::result() const {
    return finish(count_, box_, x_, y_, z_);
}

namespace {

std::uint64_t width_sum(const Runs &r, const std::stop_token &stop) {
    std::uint64_t n = 0;
    const auto spans = r.spans();
    checkpoint(stop);
    for (std::size_t i = 0; i < spans.size(); ++i) {
        if ((i & 4095u) == 0) {
            checkpoint(stop);
        }
        n += spans[i].x1 - spans[i].x0;
    }
    return n;
}

} // namespace

std::uint64_t count(const Dense &d, const std::stop_token &stop) {
    std::uint64_t n = 0;
    if (d.contiguous()) {
        const auto bytes = d.flat();
        (void)shape(d);
        checkpoint(stop);
        for (std::size_t i = 0; i < bytes.size(); ++i) {
            if ((i & 65535u) == 0) {
                checkpoint(stop);
            }
            if (bytes[i] > 1) {
                throw std::invalid_argument("Nonbinary mask byte");
            }
            n += bytes[i];
        }
    } else {
        scan(d, full(shape(d)), [&](Run r) { n += r.x1 - r.x0; }, stop);
    }
    return n;
}

std::uint64_t count(const Runs &r, const std::stop_token &stop) {
    return width_sum(r, stop);
}

std::uint64_t count(const Tiles &t, const std::stop_token &stop) {
    std::uint64_t total = 0;
    t.visit(full(t.shape()), [&](Cell, const Runs &data) { total += width_sum(data, stop); }, stop);
    return total;
}

namespace {
struct Block {
    std::uint8_t count = 0, sum = 0, first = 8, end = 0;
};

// Each index represents the eight binary cells in one machine word.
constexpr auto blocks = [] {
    std::array<Block, 256> table{};
    for (unsigned bits = 1; bits < table.size(); ++bits) {
        auto &b = table[bits];
        for (std::uint8_t i = 0; i < 8; ++i) {
            if (bits & (1u << i)) {
                ++b.count;
                b.sum += i;
                b.first = std::min(b.first, i);
                b.end = i + 1;
            }
        }
    }
    return table;
}();

struct Row {
    std::uint32_t count = 0, first = UINT32_MAX, end = 0;
    // The sum of all possible X indices is at most width*(width-1)/2.
    std::uint64_t sum = 0;
};

Row reduce_row(const std::uint8_t *data, std::uint32_t width, const std::stop_token &stop) {
    Row row;
    std::uint32_t i = 0;
    while (i < width) {
        if ((i & 65535u) == 0) {
            checkpoint(stop);
        }
        // Zero-fill the final partial word without reading beyond the window.
        std::uint64_t word = 0;
        const auto n = std::min(8u, width - i);
        if (n == 8) {
            std::memcpy(&word, data + i, 8);
        } else {
            std::memcpy(&word, data + i, n);
        }
        if (word) {
            if (word & 0xfefefefefefefefeULL) {
                throw std::invalid_argument("Nonbinary mask byte");
            }
            // On little-endian hosts, byte k contributes bit k of the high
            // byte. The validated 0/1 products occupy disjoint bit positions.
            const auto &b = blocks[(word * 0x0102040810204080ULL) >> 56];
            row.first = std::min(row.first, i + b.first);
            row.end = i + b.end;
            row.count += b.count;
            row.sum += std::uint64_t{i} * b.count + b.sum;
        }
        i += n;
    }
    return row;
}

Metrics measure_rows(const Dense &d, Window w, const std::stop_token &stop) {
    const auto size = extent(shape(d), w);
    checkpoint(stop);
    if (!cells(size)) {
        return {};
    }
    const auto [lo, hi] = w;
    Window box{hi, lo};
    std::uint64_t count = 0;
    long double sx = 0, sy = 0, sz = 0;
    for (auto z = lo.z; z < hi.z; ++z) {
        for (auto y = lo.y; y < hi.y; ++y) {
            const auto row = reduce_row(&d.at({z, y, lo.x}), size.width, stop);
            if (!row.count) {
                continue;
            }
            box.begin.x = std::min(box.begin.x, lo.x + row.first);
            box.end.x = std::max(box.end.x, lo.x + row.end);
            box.begin.y = std::min(box.begin.y, y);
            box.end.y = std::max(box.end.y, y + 1);
            box.begin.z = std::min(box.begin.z, z);
            box.end.z = z + 1;
            count += row.count;
            sx += row.sum + (lo.x + .5L) * row.count;
            sy += (y + .5L) * row.count;
            sz += (z + .5L) * row.count;
        }
    }
    return finish(count, box, sx, sy, sz);
}
} // namespace

Metrics measure(const Dense &d, Window w, const std::stop_token &stop) {
    if (std::endian::native == std::endian::little && d.strides()[2] == 1) {
        return measure_rows(d, w, stop);
    }
    Moments m;
    scan(d, w, [&](Run r) { m.add(r); }, stop);
    return m.result();
}

Metrics measure(const Runs &r, Window w, const std::stop_token &stop) {
    Moments m;
    scan(r, w, [&](Run v) { m.add(v); }, stop);
    return m.result();
}

Metrics measure(const Tiles &t, Window w, const std::stop_token &stop) {
    // Accumulation is independent of scan order. No seam merge or heap is needed.
    Moments m;
    t.visit(
        w,
        [&](Cell index, const Runs &data) {
            const auto [a, b] = t.bounds(index);
            const Window local{{std::max(w.begin.x, a.x) - a.x, std::max(w.begin.y, a.y) - a.y,
                                std::max(w.begin.z, a.z) - a.z},
                               {std::min(w.end.x, b.x) - a.x, std::min(w.end.y, b.y) - a.y,
                                std::min(w.end.z, b.z) - a.z}};
            scan(
                data, local, [&](Run r) { m.add({r.z + a.z, r.y + a.y, r.x0 + a.x, r.x1 + a.x}); },
                stop);
        },
        stop);
    return m.result();
}

Metrics measure(const Dense &d, const std::stop_token &stop) {
    return measure(d, full(shape(d)), stop);
}

Metrics measure(const Runs &r, const std::stop_token &stop) {
    return measure(r, full(r.shape()), stop);
}

Metrics measure(const Tiles &t, const std::stop_token &stop) {
    return measure(t, full(t.shape()), stop);
}

} // namespace didpix::mask
