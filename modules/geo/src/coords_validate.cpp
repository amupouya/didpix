#include "coords_rows.hpp"

namespace didpix::geo {

namespace {

template <class Point>
void inspect(std::span<const Point> input, std::span<PointStatus> output, Presence mask) {
    point_detail::check_rows(input, output, mask);
    for (std::size_t i = 0; i < input.size(); ++i) {
        // Missing rows may carry arbitrary coordinates. Classify them before examining the
        // numbers.
        if (!present(mask, i)) {
            output[i] = PointStatus::missing;
        } else {
            output[i] = finite(input[i]) ? PointStatus::valid : PointStatus::nonfinite;
        }
    }
}

} // namespace

void validate(std::span<const Point2> input, std::span<PointStatus> output, Presence mask) {
    inspect(input, output, mask);
}

void validate(std::span<const Point3> input, std::span<PointStatus> output, Presence mask) {
    inspect(input, output, mask);
}

} // namespace didpix::geo
