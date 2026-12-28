#include "coords_rows.hpp"

#include <algorithm>

namespace didpix::geo {

namespace {

template <class Point>
void reorder(std::span<const Point> input, std::span<const std::size_t> order,
             std::span<Point> output, std::span<std::uint8_t> output_mask, Presence mask) {
    point_detail::check_rows(input, output, mask);
    buf::check_batch(order, output_mask);
    if (order.size() != input.size()) {
        throw std::invalid_argument("Permutation length must match the point count");
    }
    buf::disjoint(order, output);
    buf::disjoint(input, output_mask);
    buf::disjoint(mask, output_mask);
    buf::disjoint(std::span<const Point>{output}, output_mask);

    // With N distinct indices in [0, N), every row is selected exactly once.
    // Reuse the caller's mask to avoid allocating a separate visited array.
    std::fill(output_mask.begin(), output_mask.end(), 0);
    for (const auto index : order) {
        if (index >= input.size()) {
            throw std::out_of_range("Point index outside input");
        }
        if (output_mask[index]) {
            throw std::invalid_argument("Repeated point index in permutation");
        }
        output_mask[index] = 1;
    }

    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto index = order[i];
        output_mask[i] = point_detail::checked_present(input, mask, index);
        output[i] = input[index];
    }
}

} // namespace

void permute(std::span<const Point2> input, std::span<const std::size_t> order,
             std::span<Point2> output, std::span<std::uint8_t> output_mask, Presence mask) {
    reorder(input, order, output, output_mask, mask);
}

void permute(std::span<const Point3> input, std::span<const std::size_t> order,
             std::span<Point3> output, std::span<std::uint8_t> output_mask, Presence mask) {
    reorder(input, order, output, output_mask, mask);
}

} // namespace didpix::geo
