#include "paths_ops.hpp"
#include "paths_metric.hpp"
#include "paths_runs.hpp"

namespace didpix::geo {

namespace {

using namespace path_detail;

struct Interval {
    Vec a, b;
    long double first = 0, last = 1;
    Vec start = a, finish = b;
    bool collapsed = false;

    // Record the defining face directly. Reconstructing it by interpolation
    // can put a boundary point just outside the closed window.
    bool trim(long double Vec::*axis, long double lo, long double hi) {
        const auto x = a.*axis, y = b.*axis;
        if (std::max(x, y) < lo || std::min(x, y) > hi) {
            return false;
        }
        if (x == y) {
            return true;
        }
        if (x > y) {
            std::swap(lo, hi);
        }
        const auto entry = (lo - x) / (y - x), exit = (hi - x) / (y - x);
        if (entry == exit && lo != hi) {
            collapsed = true;
        }
        if (entry > first) {
            first = entry;
            start = first == last ? finish : at(a, b, first);
        }
        if (exit < last) {
            last = exit;
            finish = last == first ? start : at(a, b, last);
        }
        if (first > last) {
            return false;
        }
        if (first == entry) {
            start.*axis = lo;
        }
        if (last == exit) {
            finish.*axis = hi;
        }
        if (first == last) {
            if (first == entry) {
                finish.*axis = lo;
            }
            if (last == exit) {
                start.*axis = hi;
            }
        }
        return true;
    }
};

bool ordered(Vec a, Vec b) {
    return a.x <= b.x && a.y <= b.y && a.z <= b.z;
}

template <class Point>
void crop(std::span<const Point> path, Point lower, Point upper, std::span<PathClip<Point>> output,
          Presence mask) {
    require_finite(lower);
    require_finite(upper);
    const auto lo = vec(lower), hi = vec(upper);
    if (!ordered(lo, hi)) {
        throw std::invalid_argument("Reversed clipping bounds");
    }
    check_output(path, mask, output);
    auto clear = [&](std::size_t i) { output[i] = {}; };
    runs(
        path, mask,
        [&](std::size_t begin, std::size_t end) {
            const bool single = end - begin == 1;
            if (!single) {
                clear(end - 1);
            }
            for (auto i = begin; i < (single ? end : end - 1); ++i) {
                const auto a = vec(path[i]), b = vec(path[single ? i : i + 1]);
                Interval t{a, b};
                if (!t.trim(&Vec::x, lo.x, hi.x) || !t.trim(&Vec::y, lo.y, hi.y) ||
                    !t.trim(&Vec::z, lo.z, hi.z)) {
                    clear(i);
                    continue;
                }
                if (path[i] == path[single ? i : i + 1]) {
                    t.last = 0;
                }
                const auto first = narrow(t.first), last = narrow(t.last);
                if (t.collapsed || (t.first < t.last && first == last)) {
                    throw std::range_error("Clipped interval collapses in double precision");
                }
                // Consecutive source edges connect only through a retained shared vertex.
                const bool starts = i == begin || !ordered(lo, a) || !ordered(a, hi);
                output[i] = {first == last ? HitKind::point : HitKind::interval,
                             point<Point>(t.start),
                             point<Point>(t.finish),
                             first,
                             last,
                             starts,
                             single};
            }
        },
        clear);
}

} // namespace

void clip(std::span<const Point2> path, Point2 lower, Point2 upper,
          std::span<PathClip<Point2>> output, Presence mask) {
    crop(path, lower, upper, output, mask);
}

void clip(std::span<const Point3> path, Point3 lower, Point3 upper,
          std::span<PathClip<Point3>> output, Presence mask) {
    crop(path, lower, upper, output, mask);
}

} // namespace didpix::geo
