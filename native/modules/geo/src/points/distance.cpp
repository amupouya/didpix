#include "detail.hpp"

namespace didpix::geo {
namespace {
template <class Point> double checked_norm(Point a, Point b) {
    const double result = point_detail::norm(a, b);
    if (!std::isfinite(result))
        throw std::range_error("Point distance is not representable");
    return result;
}

template <class Point>
void aligned(std::span<const Point> a, std::span<const Point> b,
             std::span<std::optional<double>> output, Presence mask_a, Presence mask_b) {
    point_detail::check_rows(a, output, mask_a);
    point_detail::check_rows(b, output, mask_b);
    for (std::size_t i = 0; i < a.size(); ++i) {
        // A missing operand must not hide a malformed partner.
        const bool left = point_detail::checked_present(a, mask_a, i);
        const bool right = point_detail::checked_present(b, mask_b, i);
        if (left && right)
            output[i] = checked_norm(a[i], b[i]);
        else
            output[i].reset();
    }
}

template <class Point>
void from_reference(Point reference, std::span<const Point> input,
                    std::span<std::optional<double>> output, Presence mask) {
    point_detail::require_finite(reference);
    point_detail::check_rows(input, output, mask);
    for (std::size_t i = 0; i < input.size(); ++i) {
        if (point_detail::checked_present(input, mask, i))
            output[i] = checked_norm(reference, input[i]);
        else
            output[i].reset();
    }
}
} // namespace

double distance(Point2 a, Point2 b) {
    point_detail::require_finite(a);
    point_detail::require_finite(b);
    return checked_norm(a, b);
}

double distance(Point3 a, Point3 b) {
    point_detail::require_finite(a);
    point_detail::require_finite(b);
    return checked_norm(a, b);
}

void distance(std::span<const Point2> a, std::span<const Point2> b,
              std::span<std::optional<double>> output, Presence mask_a, Presence mask_b) {
    aligned(a, b, output, mask_a, mask_b);
}

void distance(std::span<const Point3> a, std::span<const Point3> b,
              std::span<std::optional<double>> output, Presence mask_a, Presence mask_b) {
    aligned(a, b, output, mask_a, mask_b);
}

void distance(Point2 reference, std::span<const Point2> input,
              std::span<std::optional<double>> output, Presence mask) {
    from_reference(reference, input, output, mask);
}

void distance(Point3 reference, std::span<const Point3> input,
              std::span<std::optional<double>> output, Presence mask) {
    from_reference(reference, input, output, mask);
}
} // namespace didpix::geo
