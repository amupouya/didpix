#include "paths_ops.hpp"
#include "paths_metric.hpp"
#include "paths_runs.hpp"

namespace didpix::geo {

namespace {

template <class Point>
std::size_t reduce_path(std::span<const Point> path, double tolerance,
                        std::span<std::size_t> indices, SimplifyScratch scratch, Presence mask) {
    using namespace path_detail;
    if (!std::isfinite(tolerance) || tolerance < 0) {
        throw std::invalid_argument("Invalid simplification tolerance");
    }
    auto [keep, pending] = scratch;
    check_output(path, mask, indices);
    check_output(path, mask, keep);
    check_output(path, mask, pending);
    buf::disjoint(std::span<const std::size_t>{indices}, keep);
    buf::disjoint(std::span<const std::size_t>{indices}, pending);
    buf::disjoint(Presence{keep}, pending);
    std::size_t count = 0;
    runs(
        path, mask,
        [&](std::size_t begin, std::size_t end) {
            std::fill(keep.begin() + begin, keep.begin() + end, 0);
            keep[begin] = keep[end - 1] = 1;
            std::size_t size = 0;
            pending[size++] = {begin, end - 1};
            while (size) {
                const auto [first, last] = pending[--size];
                const SegmentFor<Point> edge{path[first], path[last]};
                long double farthest = tolerance;
                auto split = first;
                for (auto i = first + 1; i < last; ++i) {
                    const auto d = project_to(edge, path[i]).distance;
                    // At zero tolerance, do not split a straight line due to
                    // rounding at a nonrepresentable projection parameter.
                    if (d > farthest && (tolerance != 0 || !on_segment(edge, path[i]))) {
                        farthest = d;
                        split = i;
                    }
                }
                if (split == first) {
                    continue;
                }
                keep[split] = 1;
                // Each pending interval owns at least one distinct source edge.
                if (split - first > 1) {
                    pending[size++] = {first, split};
                }
                if (last - split > 1) {
                    pending[size++] = {split, last};
                }
            }
            for (auto i = begin; i < end; ++i) {
                if (keep[i]) {
                    indices[count++] = i;
                }
            }
        },
        [&](std::size_t i) { keep[i] = 0; });
    return count;
}

} // namespace

std::size_t simplify(std::span<const Point2> path, double tolerance, std::span<std::size_t> indices,
                     SimplifyScratch scratch, Presence mask) {
    return reduce_path(path, tolerance, indices, scratch, mask);
}

std::size_t simplify(std::span<const Point3> path, double tolerance, std::span<std::size_t> indices,
                     SimplifyScratch scratch, Presence mask) {
    return reduce_path(path, tolerance, indices, scratch, mask);
}

} // namespace didpix::geo
