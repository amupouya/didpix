#include <didpix/geo/pred.hpp>
#include <didpix/buf/access.hpp>

namespace didpix::geo {

namespace {

// Check all span relationships once before invoking the scalar predicate for each aligned row.
template <class Out, class Op, class... In>
void aligned(std::span<Out> out, Op op, std::span<const In>... inputs) {
    (buf::check_batch(inputs, out), ...);
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = op(inputs[i]...);
    }
}

} // namespace

void orientation(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
                 std::span<int> output) {
    aligned(output, [](Point2 p, Point2 q, Point2 r) { return orientation(p, q, r); }, a, b, c);
}

void coplanar(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
              std::span<const Point3> d, std::span<std::uint8_t> output) {
    aligned(
        output, [](Point3 p, Point3 q, Point3 r, Point3 s) { return coplanar(p, q, r, s); }, a, b,
        c, d);
}

void collinear(std::span<const Point2> a, std::span<const Point2> b, std::span<const Point2> c,
               std::span<std::uint8_t> output) {
    aligned(output, [](Point2 p, Point2 q, Point2 r) { return collinear(p, q, r); }, a, b, c);
}

void collinear(std::span<const Point3> a, std::span<const Point3> b, std::span<const Point3> c,
               std::span<std::uint8_t> output) {
    aligned(output, [](Point3 p, Point3 q, Point3 r) { return collinear(p, q, r); }, a, b, c);
}

} // namespace didpix::geo
