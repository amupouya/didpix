#include <didpix/mask/runs.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>

namespace didpix::mask {

namespace {

void fill(const Writable &out, Run r, std::uint8_t value, const std::stop_token &stop) {
    auto p = &out.at({r.z, r.y, r.x0});
    const auto stride = out.strides()[2];
    auto remaining = r.x1 - r.x0;
    while (remaining) {
        checkpoint(stop);

        // Bound each write so cancellation stays observable even inside a single very long run.
        const auto n = std::min(remaining, 65536u);
        if (stride == 1) {
            std::fill_n(p, n, value);
        } else {
            for (std::uint32_t i = 0; i < n; ++i) {
                *p = value;
                if (i + 1 < n) {
                    p += stride;
                }
            }
        }
        remaining -= n;
        if (remaining) {
            p += stride == 1 ? static_cast<std::ptrdiff_t>(n) : stride;
        }
    }
}

} // namespace

void read(const Runs &input, Window w, const Writable &out, const std::stop_token &stop) {
    const auto s = extent(input.shape(), w);
    if (shape(out) != s) {
        throw std::invalid_argument("Decode shape mismatch");
    }
    buf::disjoint(input.spans(), out.footprint());
    checkpoint(stop);
    if (!cells(s)) {
        return;
    }
    for (std::uint32_t z = 0; z < s.depth; ++z) {
        for (std::uint32_t y = 0; y < s.height; ++y) {
            fill(out, {z, y, 0, s.width}, 0, stop);
        }
    }
    auto lo = w.begin;
    scan(
        input, w,
        [&](Run r) { fill(out, {r.z - lo.z, r.y - lo.y, r.x0 - lo.x, r.x1 - lo.x}, 1, stop); },
        stop);
}

void decode(const Runs &input, const Writable &out, const std::stop_token &stop) {
    read(input, full(input.shape()), out, stop);
}

} // namespace didpix::mask
