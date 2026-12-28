#include "coords_rows.hpp"

#include <type_traits>

namespace didpix::geo {

namespace {

void update(AxisExtrema &axis, double value, std::size_t i) {
    // Strict comparisons preserve the earliest index across ties.
    if (value < axis.min) {
        axis.min = value;
        axis.min_index = i;
    }
    if (value > axis.max) {
        axis.max = value;
        axis.max_index = i;
    }
}

template <class Result, class Point>
std::optional<Result> reduce(std::span<const Point> input, Presence mask) {
    check_presence(mask, input.size());
    std::optional<Result> result;
    for (std::size_t i = 0; i < input.size(); ++i) {
        if (!point_detail::checked_present(input, mask, i)) {
            continue;
        }
        const auto &p = input[i];
        if (!result) {
            // Seed from the first present row, which can follow any number of gaps.
            result.emplace();
            result->x = {p.x, p.x, i, i};
            result->y = {p.y, p.y, i, i};
            if constexpr (std::is_same_v<Point, Point3>) {
                result->z = {p.z, p.z, i, i};
            }
            continue;
        }
        update(result->x, p.x, i);
        update(result->y, p.y, i);
        if constexpr (std::is_same_v<Point, Point3>) {
            update(result->z, p.z, i);
        }
    }
    return result;
}

} // namespace

std::optional<Extrema2> extrema(std::span<const Point2> input, Presence mask) {
    return reduce<Extrema2>(input, mask);
}

std::optional<Extrema3> extrema(std::span<const Point3> input, Presence mask) {
    return reduce<Extrema3>(input, mask);
}

} // namespace didpix::geo
