#include <didpix/pipe/run.hpp>
#include <algorithm>
#include <array>
#include <cstring>
#include <type_traits>

namespace didpix::pipe {

Kernel point_kernel(Spatial motion) {
    return [motion = std::move(motion)](Call call) {
        if (call.inputs.size() != 1 || call.outputs.size() != 1) {
            throw std::invalid_argument("Expected one XYZ point table");
        }
        const auto &input = call.inputs.front();
        auto &output = call.outputs.front();
        if (input.layout.shape.size() != 2 || input.layout.shape[1] != 3 ||
            input.layout.item != sizeof(double)) {
            throw std::invalid_argument("Expected float64 XYZ rows");
        }
        output.layout.check(input.layout);
        if (input.bytes.size() != input.layout.bytes() ||
            output.bytes.size() < input.bytes.size()) {
            throw std::invalid_argument("Incomplete XYZ storage");
        }
        output.layout = input.layout;

        // Byte feeds may be unaligned and do not establish Point3 lifetimes.
        // Transfer fixed-size blocks into typed storage, never one allocation per row.
        static_assert(std::is_trivially_copyable_v<geo::Point3> &&
                      sizeof(geo::Point3) == 3 * sizeof(double));
        std::array<geo::Point3, 256> source, dest;
        const auto rows = input.layout.shape[0];
        for (size_t first = 0; first < rows; first += source.size()) {
            const auto count = std::min(source.size(), rows - first);
            const auto offset = first * sizeof(geo::Point3);
            std::memcpy(source.data(), input.bytes.data() + offset, count * sizeof(geo::Point3));
            move_points(motion, std::span(source).first(count), std::span(dest).first(count),
                        call.stop);
            std::memcpy(output.bytes.data() + offset, dest.data(), count * sizeof(geo::Point3));
        }
    };
}

} // namespace didpix::pipe
