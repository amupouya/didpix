#pragma once

/// @file
/// @brief Geometric predicates for robust decisions in two and three dimensions.

#include <didpix/geo/coords.hpp>

namespace didpix::geo {

/// Determinant of (b-a, c-a). Its sign is exact for finite binary64 inputs.
/// Magnitude is approximate and can saturate at the range of long double.
[[nodiscard]] long double turn(Point2 a, Point2 b, Point2 c);

/// Sign of the scalar triple product (b-a) dot ((c-a) cross (d-a)).
[[nodiscard]] int side(Point3 a, Point3 b, Point3 c, Point3 d);

/// Exact perpendicularity of two nonzero rays with a common vertex.
[[nodiscard]] bool right_angle(Point2 a, Point2 vertex, Point2 b);

/// Sign of the determinant of b-a and c-a, in numeric axis order.
[[nodiscard]] int orientation(Point2 a, Point2 b, Point2 c);

/// Test whether four spatial points lie in a common plane.
[[nodiscard]] bool coplanar(Point3 a, Point3 b, Point3 c, Point3 d);

/// Test collinearity on the full supporting line, including repeated points.
[[nodiscard]] bool collinear(Point2 a, Point2 b, Point2 c);

/// Test collinearity in all three coordinate planes.
[[nodiscard]] bool collinear(Point3 a, Point3 b, Point3 c);

/// One signed turn per aligned triple.
void orientation(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
                 std::span<int> output);

/// One byte per quadruple, 1 for coplanar and 0 otherwise.
void coplanar(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
              std::span<const Point3> d, std::span<std::uint8_t> output);

/// One byte per planar triple, 1 for collinear and 0 otherwise.
void collinear(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
               std::span<std::uint8_t> output);

/// One byte per spatial triple, 1 for collinear and 0 otherwise.
void collinear(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
               std::span<std::uint8_t> output);

} // namespace didpix::geo
