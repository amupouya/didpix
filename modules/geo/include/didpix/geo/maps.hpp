#pragma once

/// @file
/// @brief Planar projective transformations and pixel-coordinate conventions.

#include <cstdint>
#include <didpix/geo/coords.hpp>
#include <array>

namespace didpix::geo {

/// A nonsingular row-major homography acting on column vectors [x,y,1].
/// Matrix coefficients are defined up to a common nonzero scale.
class Map2 {
public:
    using Matrix = std::array<double, 9>;

    /// Rejects nonfinite or singular inputs. Near singular maps are subject to numerical
    /// conditioning.
    Map2() = default;

    /// Construct from nine row-major coefficients.
    explicit Map2(Matrix matrix);

    [[nodiscard]] const Matrix &matrix() const noexcept { return m_; }

private:
    Matrix m_{1, 0, 0, 0, 1, 0, 0, 0, 1};
};

/// Compose in application order, second(first(p)).
[[nodiscard]] Map2 then(const Map2 &first, const Map2 &second);

/// Map destination coordinates back to their source.
[[nodiscard]] Map2 inverse(const Map2 &map);

/// Shift points in the current coordinate system.
[[nodiscard]] Map2 translate(Vec2 offset);

/// Scale each axis independently about the origin.
[[nodiscard]] Map2 scale(double x, double y);

/// Move the origin to the supplied source corner. Does not clip.
[[nodiscard]] Map2 crop(Point2 origin);

/// Positive radians turn from +x towards +y.
[[nodiscard]] Map2 rotate(double radians, Point2 center = {});

/// Dimensions in pixels, in width then height order.
struct Extent2 {
    std::uint32_t width, height;
};

/// Edges span [0,width]. With centers, integer coordinates name pixel centers.
enum class Pixels : std::uint8_t { edges, centers };

/// Map between image sizes while preserving the chosen pixel convention.
[[nodiscard]] Map2 resize(Extent2 from, Extent2 to, Pixels convention = Pixels::edges);

/// Reflect about the image center along the selected axes.
[[nodiscard]] Map2 flip(Extent2 size, bool horizontal, bool vertical,
                        Pixels convention = Pixels::edges);

/// Keep the mapping and integer borders together so callers use the same rounding.
struct Padding {
    Map2 map;
    Extent2 resized;
    std::uint32_t left, top, right, bottom;
};

/// Round scaled dimensions to nearest (ties up), at least one pixel. Odd residuals go right/bottom.
[[nodiscard]] Padding letterbox(Extent2 from, Extent2 to, Pixels convention = Pixels::edges);

/// The sign of the homogeneous weight identifies edges crossing the horizon.
/// A zero sign means at infinity and no Cartesian point is available.
struct Mapped {
    Point2 point;
    int side;
};

/// Inspect the returned side before using the Cartesian coordinates.
[[nodiscard]] Mapped map_point(const Map2 &map, Point2 p);

/// One result per finite input. Outputs must be disjoint.
void map_points(const Map2 &map, std::span<const Point2> input, std::span<Mapped> output);

} // namespace didpix::geo
