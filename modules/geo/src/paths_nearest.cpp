#include "paths_ops.hpp"
#include "paths_metric.hpp"
#include "paths_runs.hpp"

namespace didpix::geo {

namespace {

template <class Point>
std::optional<PathHit<Point>> search(Point query, std::span<const Point> path, Presence mask) {
    using namespace path_detail;
    require_finite(query);
    std::optional<Foot> best;
    std::size_t index = 0;
    bool isolated = false;
    runs(
        path, mask,
        [&](std::size_t begin, std::size_t end) {
            // A singleton behaves like a point segment but retains vertex provenance.
            const bool single = end - begin == 1;
            const auto stop = single ? end : end - 1;
            for (auto i = begin; i < stop; ++i) {
                const SegmentFor<Point> s{path[i], path[single ? i : i + 1]};
                const auto candidate = project_to(s, query);
                if (!best || candidate.distance < best->distance) {
                    best = candidate;
                    index = i;
                    isolated = single;
                }
            }
        },
        [](std::size_t) {});
    if (!best) {
        return std::nullopt;
    }
    return PathHit<Point>{
        point<Point>(best->point), {index, narrow(best->t), isolated}, narrow(best->distance)};
}

} // namespace

std::optional<PathHit<Point2>> nearest_on_path(Point2 query, std::span<const Point2> path,
                                               Presence mask) {
    return search(query, path, mask);
}

std::optional<PathHit<Point3>> nearest_on_path(Point3 query, std::span<const Point3> path,
                                               Presence mask) {
    return search(query, path, mask);
}

} // namespace didpix::geo
