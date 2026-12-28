#include <didpix/mask/measure.hpp>
#include <algorithm>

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

Metrics Moments::result() const {
    if (!count_) {
        return {};
    }
    return {count_, box_, Center{double(x_ / count_), double(y_ / count_), double(z_ / count_)}};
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

Metrics measure(const Dense &d, Window w, const std::stop_token &stop) {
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
