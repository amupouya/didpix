#include "audit_sweep.hpp"
#include <didpix/mask/runs.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>

namespace didpix::raster::detail {
namespace {

enum Region : unsigned { source = 1, cells = 2 };

struct Edge {
    geo::Point2 low, high;
    Region region;

    long double x(double y) const {
        if (low.x == high.x || y == low.y) {
            return low.x;
        }
        if (y == high.y) {
            return high.x;
        }
        // Interpolate from the nearer endpoint to avoid losing a tiny
        // displacement when a fraction near one rounds up to one.
        const long double below = static_cast<long double>(y) - low.y;
        const long double above = static_cast<long double>(high.y) - y;
        const long double height = static_cast<long double>(high.y) - low.y;
        return below <= above ? std::lerp<long double>(low.x, high.x, below / height)
                              : std::lerp<long double>(high.x, low.x, above / height);
    }
};

void append(std::vector<Edge> &edges, geo::PolyView polygons, Region region) {
    const auto add = [&](const geo::Ring &ring) {
        auto a = ring.back();
        for (auto b : ring) {
            if (a.y < b.y) {
                edges.push_back({a, b, region});
            } else if (b.y < a.y) {
                edges.push_back({b, a, region});
            }
            a = b;
        }
    };
    for (const auto &part : polygons) {
        add(part.shell);
        for (const auto &hole : part.holes) {
            add(hole);
        }
    }
}

struct Line {
    long double begin, end;
    Region region;
};

struct Crossing {
    long double x;
    Region region;
    bool vertical;
};

// All scratch space is reused across height bands. No rows are visited
// between events, even for a sparse mask spanning billions of grid cells.
struct Sweep {
    std::vector<Line> lines;
    std::vector<long double> walls, cuts;
    std::vector<Crossing> crossings;
    long double missing = 0, added = 0;
    std::size_t remaining;

    // Each input is simple, so only a source edge crossing a vertical cell
    // wall can change their joint order inside this band.
    bool split() {
        cuts.assign({0, 1});
        std::sort(walls.begin(), walls.end());
        for (const auto &line : lines) {
            if (line.begin == line.end) {
                continue;
            }
            const auto [left, right] = std::minmax(line.begin, line.end);
            auto wall = std::upper_bound(walls.begin(), walls.end(), left);
            for (; wall != walls.end() && *wall < right; ++wall) {
                if (remaining < lines.size()) {
                    return false;
                }
                remaining -= lines.size();
                const auto t = (*wall - line.begin) / (line.end - line.begin);
                if (t <= 0 || t >= 1) {
                    return false;
                }
                cuts.push_back(t);
            }
        }
        std::sort(cuts.begin(), cuts.end());
        cuts.erase(std::unique(cuts.begin(), cuts.end()), cuts.end());
        return true;
    }

    // Ordered widths are affine between cuts, so midpoint integration is
    // exact in real arithmetic. Count both losses directly to keep small
    // fragments even when almost the entire region is shared.
    bool integrate(long double t, long double height) {
        crossings.clear();
        for (const auto &line : lines) {
            crossings.push_back(
                {std::lerp(line.begin, line.end, t), line.region, line.begin == line.end});
        }
        std::ranges::sort(crossings, {}, &Crossing::x);
        unsigned inside = 0;
        Crossing previous{};
        for (const auto &point : crossings) {
            const auto width = point.x - previous.x;
            if (inside == source || inside == cells) {
                // Coincident vertical walls are exact. Do not infer an order
                // from the last few bits of two interpolated coordinates.
                if ((!previous.vertical || !point.vertical) &&
                    width <= 32 * std::numeric_limits<long double>::epsilon() * point.x) {
                    return false;
                }
                (inside == source ? missing : added) += width * height;
            }
            inside ^= point.region;
            previous = point;
        }
        return inside == 0;
    }

    bool band(const std::vector<const Edge *> &active, double low, double high) {
        if (remaining < active.size()) {
            return false;
        }
        remaining -= active.size();
        lines.clear();
        walls.clear();
        for (const auto *edge : active) {
            const auto a = edge->x(low), b = edge->x(high);
            if (a == b && edge->low.x != edge->high.x) {
                return false;
            }
            lines.push_back({a, b, edge->region});
            if (edge->region == cells) {
                walls.push_back(edge->low.x);
            }
        }
        if (!split()) {
            return false;
        }
        const auto height = static_cast<long double>(high) - low;
        for (std::size_t i = 1; i < cuts.size(); ++i) {
            const auto a = cuts[i - 1], b = cuts[i];
            const auto mid = std::midpoint(a, b);
            if (mid == a || mid == b || !integrate(mid, (b - a) * height)) {
                return false;
            }
        }
        return true;
    }
};

} // namespace

std::optional<Loss> sweep(geo::PolyView visible, geo::PolyView observed,
                          const std::stop_token &stop) {
    std::vector<Edge> edges;
    append(edges, visible, source);
    append(edges, observed, cells);
    mask::checkpoint(stop);
    std::ranges::sort(edges, {}, [](const Edge &edge) { return edge.low.y; });

    // Charge every active edge per interval, including extra wall cuts.
    // This bounds sorting work by O(E log E) before falling back.
    Sweep sweep{};
    constexpr std::size_t visits_per_edge = 64;
    sweep.remaining = visits_per_edge * edges.size();
    std::vector<const Edge *> active;
    auto next = edges.begin();
    double y = 0;
    while (next != edges.end() || !active.empty()) {
        mask::checkpoint(stop);
        if (active.empty()) {
            y = next->low.y;
        }
        while (next != edges.end() && next->low.y == y) {
            active.push_back(&*next++);
        }
        double end = next == edges.end() ? active.front()->high.y : next->low.y;
        for (const auto *edge : active) {
            end = std::min(end, edge->high.y);
        }
        if (!sweep.band(active, y, end)) {
            return std::nullopt;
        }
        std::erase_if(active, [end](const Edge *edge) { return edge->high.y == end; });
        y = end;
    }
    const Loss result{static_cast<double>(sweep.missing), static_cast<double>(sweep.added)};
    if ((sweep.missing > 0 && result.missing == 0) || (sweep.added > 0 && result.added == 0)) {
        return std::nullopt;
    }
    return result;
}

} // namespace didpix::raster::detail
