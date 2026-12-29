#include <didpix/mask/dense.hpp>
#include <limits>

namespace didpix::mask {

std::uint64_t cells(Shape s) {
    if (!s.depth) {
        return 0;
    }

    // Two 32-bit dimensions fit in a 64-bit plane. Check the depth separately before
    // multiplying.
    const auto plane = std::uint64_t{s.width} * s.height;
    if (plane > std::numeric_limits<std::uint64_t>::max() / s.depth) {
        throw std::overflow_error("Mask volume exceeds uint64");
    }
    return plane * s.depth;
}

Window full(Shape s) {
    (void)cells(s);
    return {{}, {s.width, s.height, s.depth}};
}

Window rect(std::uint32_t x0, std::uint32_t y0, std::uint32_t x1, std::uint32_t y1) {
    return {{x0, y0, 0}, {x1, y1, 1}};
}

Shape extent(Shape s, Window w) {
    (void)cells(s);
    auto [a, b] = w;
    if (a.x > b.x || a.y > b.y || a.z > b.z) {
        throw std::invalid_argument("Reversed mask window");
    }
    if (b.x > s.width || b.y > s.height || b.z > s.depth) {
        throw std::out_of_range("Window exceeds mask");
    }
    return {b.x - a.x, b.y - a.y, b.z - a.z};
}

void check_cell(Shape s, Cell p) {
    if (p.x >= s.width || p.y >= s.height || p.z >= s.depth) {
        throw std::out_of_range("Cell outside mask");
    }
}

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Mask operation cancelled");
    }
}

} // namespace didpix::mask
