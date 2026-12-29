#include "rle_wire.hpp"
#include <algorithm>
#include <set>

namespace didpix::fmt::rle {
namespace {
using detail::limit;
struct Writer {
    const Limits &l;
    Counts counts{};
    uint64_t end = 0;
    void add(uint64_t n) {
        limit(counts.size() >= l.counts || counts.size() >= l.bytes / sizeof(uint64_t));
        counts.push_back(n);
    }
    void span(uint64_t start, uint64_t stop) {
        if (start == end && !counts.empty()) {
            counts.back() += stop - start;
        } else {
            add(start - end);
            add(stop - start);
        }
        end = stop;
    }
    Counts finish(uint64_t pixels) {
        if (end < pixels) {
            add(pixels - end);
        }
        return std::move(counts);
    }
};
struct Edge {
    uint32_t line, first, last;
};

/// Each rectangle toggles two endpoints at its start and end. Processing
/// coincident boundaries together cancels internal seams. The active set
/// contains maximal intervals even when many adjacent runs share a border.
class Sweep {
public:
    explicit Sweep(const Limits &limits) : l(limits) {}
    void rectangle(uint32_t begin, uint32_t end, uint32_t first, uint32_t last) {
        if (begin == end || first == last) {
            return;
        }
        limit(l.events - edges.size() < 2);
        edges.push_back({begin, first, last});
        edges.push_back({end, first, last});
    }
    template <class Emit> void apply(Emit emit) {
        mask::checkpoint(l.stop);
        std::ranges::sort(edges, {}, &Edge::line);
        std::set<uint32_t> active;
        auto toggle = [&](uint32_t x) {
            auto it = active.lower_bound(x);
            if (it != active.end() && *it == x) {
                active.erase(it);
            } else {
                limit(active.size() >= l.active);
                active.emplace_hint(it, x);
            }
        };
        for (size_t i = 0; i < edges.size();) {
            auto line = edges[i].line;
            do {
                if (!(i % 1024)) {
                    mask::checkpoint(l.stop);
                }
                toggle(edges[i].first);
                toggle(edges[i].last);
                ++i;
            } while (i < edges.size() && edges[i].line == line);
            if (!active.empty() && i < edges.size()) {
                emit(line, edges[i].line, active);
            }
        }
    }

private:
    const Limits &l;
    std::vector<Edge> edges;
};
template <class Emit> void intervals(const std::set<uint32_t> &active, const Limits &l, Emit emit) {
    size_t i = 0;
    for (auto it = active.begin(); it != active.end();) {
        if (!(i++ % 1024)) {
            mask::checkpoint(l.stop);
        }
        auto a = *it++;
        auto b = *it++;
        emit(a, b);
    }
}

void lines(uint64_t &left, uint64_t count) {
    limit(count > left);
    left -= count;
}
mask::Shape window(mask::Shape image, mask::Window crop) {
    detail::area(image);
    auto shape = mask::extent(image, crop);
    detail::area(shape);
    return shape;
}
} // namespace

Counts coco(const mask::Runs &input, const Limits &l) {
    auto shape = input.shape();
    auto size = detail::area(shape);
    limit(input.spans().size() > l.runs);
    Sweep sweep(l);
    for (auto r : input.spans()) {
        mask::checkpoint(l.stop);
        sweep.rectangle(r.x0, r.x1, r.y, r.y + 1);
    }
    Writer writer{l};
    uint64_t left = l.lines;
    sweep.apply([&](uint64_t first, uint64_t end, const auto &active) {
        // Whole columns merge into one foreground count regardless of width.
        if (active.size() == 2 && *active.begin() == 0 && *active.rbegin() == shape.height) {
            writer.span(first * shape.height, end * shape.height);
            return;
        }
        lines(left, end - first);
        for (auto x = first; x < end; ++x) {
            intervals(active, l, [&](uint32_t a, uint32_t b) {
                writer.span(x * shape.height + a, x * shape.height + b);
            });
        }
    });
    return writer.finish(size);
}

namespace {
template <class Encoding> mask::Runs columns(mask::Shape shape, Encoding counts, const Limits &l) {
    Sweep sweep(l);
    auto h = shape.height;
    detail::scan(counts, shape, l, [&](size_t i, uint64_t start, uint64_t n) {
        if (!(i % 2)) {
            return;
        }
        auto end = start + n;
        auto x = static_cast<uint32_t>(start / h), y = static_cast<uint32_t>(start % h);
        auto stop = static_cast<uint32_t>(end / h), tail = static_cast<uint32_t>(end % h);
        if (x == stop) {
            sweep.rectangle(y, tail, x, x + 1);
            return;
        }
        if (y) {
            sweep.rectangle(y, h, x, x + 1);
            ++x;
        }
        sweep.rectangle(0, h, x, stop);
        if (tail) {
            sweep.rectangle(0, tail, stop, stop + 1);
        }
    });
    mask::Builder builder(shape, l.runs);
    uint64_t left = l.lines;
    sweep.apply([&](uint32_t first, uint32_t end, const auto &active) {
        lines(left, end - first);
        for (auto y = first; y < end; ++y) {
            intervals(active, l, [&](uint32_t a, uint32_t b) { builder.append({0, y, a, b}); });
        }
    });
    return std::move(builder).finish();
}
} // namespace
mask::Runs coco(mask::Shape shape, std::span<const uint64_t> counts, const Limits &l) {
    return columns(shape, counts, l);
}
mask::Runs coco(mask::Shape shape, std::string_view packed, const Limits &l) {
    return columns(shape, packed, l);
}

Counts cvat(const mask::Runs &input, mask::Window crop, const Limits &l) {
    auto shape = window(input.shape(), crop);
    limit(input.spans().size() > l.runs);
    mask::checkpoint(l.stop);
    Writer writer{l};
    for (auto r : input.spans()) {
        mask::checkpoint(l.stop);
        if (r.x0 < crop.begin.x || r.x1 > crop.end.x || r.y < crop.begin.y || r.y >= crop.end.y) {
            throw std::invalid_argument("CVAT crop omits foreground");
        }
        auto row = uint64_t(r.y - crop.begin.y) * shape.width;
        writer.span(row + r.x0 - crop.begin.x, row + r.x1 - crop.begin.x);
    }
    return writer.finish(mask::cells(shape));
}

mask::Runs cvat(mask::Shape image, mask::Window crop, std::span<const uint64_t> counts,
                const Limits &l) {
    auto shape = window(image, crop);
    mask::Builder builder(image, l.runs);
    auto left = l.lines;
    detail::scan(counts, shape, l, [&](size_t i, uint64_t start, uint64_t n) {
        if (!(i % 2)) {
            return;
        }
        while (n) {
            mask::checkpoint(l.stop);
            lines(left, 1);
            auto x = static_cast<uint32_t>(start % shape.width);
            auto y = static_cast<uint32_t>(start / shape.width);
            auto size = static_cast<uint32_t>(std::min<uint64_t>(shape.width - x, n));
            builder.append({0, crop.begin.y + y, crop.begin.x + x, crop.begin.x + x + size});
            start += size;
            n -= size;
        }
    });
    return std::move(builder).finish();
}
} // namespace didpix::fmt::rle
