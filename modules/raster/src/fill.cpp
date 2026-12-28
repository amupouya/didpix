#include <didpix/raster/fill.hpp>
#include <didpix/geo/pred.hpp>
#include <algorithm>
#include <cmath>
#include <numeric>

namespace didpix::raster {

namespace {

using Index = std::uint32_t;

// First cell whose center is at or beyond x. Clamp before the integer cast.
Index cut(double x, Index lo, Index hi) {
    if (x <= lo + .5) {
        return lo;
    }
    if (x > hi - .5) {
        return hi;
    }
    return static_cast<Index>(std::ceil(x - .5));
}

Index crossing(geo::Point2 a, geo::Point2 b, double y, Index lo, Index hi) {
    // Interpolation is a hint only. Check both neighboring centers with
    // exact signs, including ties and cancellation at large offsets.
    const auto left = [&](Index x) { return geo::orientation(a, b, {x + .5, y}) > 0; };
    const auto dy = b.y - a.y;
    if (std::isfinite(dy)) {
        const auto guess = cut(std::lerp(a.x, b.x, (y - a.y) / dy), lo, hi);
        if (guess > lo && !left(guess - 1)) {
            hi = guess - 1;
        } else if (guess < hi && left(guess)) {
            lo = guess + 1;
        } else {
            return guess;
        }
    }
    while (lo < hi) {
        const auto mid = std::midpoint(lo, hi);
        if (left(mid)) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

// Clipping and pixel-center sampling can collapse a gap or an entire span.
// Compact the pairs in place so the same capacity serves the next scanline.
std::size_t merge_cuts(std::vector<Index> &cuts) {
    std::sort(cuts.begin(), cuts.end());
    if (cuts.size() % 2) {
        throw std::logic_error("Unpaired polygon edge");
    }
    std::size_t used = 0;
    for (std::size_t i = 0; i < cuts.size(); i += 2) {
        if (cuts[i] == cuts[i + 1]) {
            continue;
        }
        if (used && cuts[used - 1] == cuts[i]) {
            cuts[used - 1] = cuts[i + 1];
        } else {
            cuts[used++] = cuts[i];
            cuts[used++] = cuts[i + 1];
        }
    }
    return used;
}

} // namespace

Fill::Fill(geo::PolyView region, mask::Shape grid, std::size_t max_vertices,
           const std::stop_token &stop)
    : grid_(grid), left_(grid.width) {
    mask::checkpoint(stop);
    (void)mask::cells(grid);
    auto charge = [&](const geo::Ring &ring) {
        if (ring.size() > max_vertices) {
            throw std::length_error("Fill vertex limit");
        }
        max_vertices -= ring.size();
    };
    for (const auto &poly : region) {
        charge(poly.shell);
        for (const auto &hole : poly.holes) {
            charge(hole);
        }
    }
    if (auto result = geo::validate(region); result.issue != geo::PolyIssue::none) {
        throw std::invalid_argument(result.reason);
    }
    auto add = [&](const geo::Ring &ring) {
        auto prev = ring.back();
        for (auto point : ring) {
            auto a = prev, b = point;
            prev = point;
            if (a.y > b.y) {
                std::swap(a, b);
            }
            const auto first = cut(a.y, 0, grid.height), end = cut(b.y, 0, grid.height);
            if (first == end) {
                continue;
            }
            left_ = std::min(left_, cut(std::min(a.x, b.x), 0, grid.width));
            right_ = std::max(right_, cut(std::max(a.x, b.x), 0, grid.width));
            edges_.push_back({a, b, first, end, end});
        }
    };
    for (const auto &poly : region) {
        mask::checkpoint(stop);
        add(poly.shell);
        for (const auto &hole : poly.holes) {
            add(hole);
        }
    }
    std::sort(edges_.begin(), edges_.end(),
              [](const Edge &a, const Edge &b) { return a.first < b.first; });
    // A balanced interval tree stored in the sorted edge array. A distant
    // crop skips expired subtrees without allocating a row index by height.
    auto index = [&](auto &self, std::span<Edge> nodes) -> Index {
        if (nodes.empty()) {
            return 0;
        }
        const auto mid = nodes.size() / 2;
        auto &e = nodes[mid];
        return e.subtree_end = std::max(
                   {e.end, self(self, nodes.first(mid)), self(self, nodes.subspan(mid + 1))});
    };
    index(index, edges_);
    mask::checkpoint(stop);
}

mask::Runs Fill::runs(mask::Window w, std::size_t limit, const std::stop_token &stop) const {
    mask::checkpoint(stop);
    const auto size = mask::extent(grid_, w);
    if (size.depth > 1) {
        throw std::invalid_argument("Fill needs a single slice");
    }
    if (!mask::cells(size) || left_ >= right_ || w.end.x <= left_ || w.begin.x >= right_) {
        return mask::Runs(grid_);
    }
    mask::Builder result(grid_, limit);
    std::vector<const Edge *> active;
    std::vector<Index> cuts;
    auto y = w.begin.y;
    // Edges starting before the window can still cross its first row. The
    // subtree maximum lets us skip a whole branch that already ended.
    auto seed = [&](auto &self, std::span<const Edge> nodes) -> void {
        if (nodes.empty() || nodes.front().first >= y) {
            return;
        }
        const auto mid = nodes.size() / 2;
        const auto &e = nodes[mid];
        if (e.subtree_end <= y) {
            return;
        }
        self(self, nodes.first(mid));
        if (e.first < y && e.end > y) {
            active.push_back(&e);
        }
        self(self, nodes.subspan(mid + 1));
    };
    seed(seed, edges_);
    auto next = std::lower_bound(edges_.begin(), edges_.end(), y,
                                 [](const Edge &e, Index row) { return e.first < row; });
    while (y < w.end.y) {
        mask::checkpoint(stop);
        std::erase_if(active, [y](const Edge *e) { return e->end <= y; });
        if (active.empty()) {
            if (next == edges_.end() || next->first >= w.end.y) {
                break;
            }
            y = next->first;
        }
        while (next != edges_.end() && next->first == y) {
            active.push_back(&*next++);
        }
        cuts.clear();
        // Vertical edges and edges wholly outside the crop have constant
        // cuts. Skip an entire empty slab, even for very tall sparse grids.
        auto until = next == edges_.end() ? w.end.y : std::min(w.end.y, next->first);
        for (const auto *e : active) {
            const auto lo = w.begin.x, hi = w.end.x;
            const auto a = e->a, b = e->b;
            if (a.x == b.x || std::max(a.x, b.x) <= lo + .5 || std::min(a.x, b.x) > hi - .5) {
                until = std::min(until, e->end);
                cuts.push_back(cut(a.x, lo, hi));
            } else {
                until = y + 1;
                cuts.push_back(crossing(a, b, y + .5, lo, hi));
            }
        }
        const auto used = merge_cuts(cuts);
        if (!used) {
            y = until;
        }
        for (; y < until; ++y) {
            mask::checkpoint(stop);
            for (std::size_t i = 0; i < used; i += 2) {
                result.append({w.begin.z, y, cuts[i], cuts[i + 1]});
            }
        }
    }
    mask::checkpoint(stop);
    return std::move(result).finish();
}

std::vector<mask::Runs> Fill::windows(std::span<const mask::Window> queries, std::size_t limit,
                                      const std::stop_token &stop) const {
    mask::checkpoint(stop);
    std::vector<mask::Runs> result;
    result.reserve(queries.size());
    for (auto w : queries) {
        result.push_back(runs(w, limit, stop));
        limit -= result.back().spans().size();
    }
    return result;
}

} // namespace didpix::raster
