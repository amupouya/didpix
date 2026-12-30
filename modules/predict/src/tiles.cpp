#include <didpix/predict/tiles.hpp>

namespace didpix::predict {
namespace {
size_t count(int extent, int size, int overlap) {
    if (size <= 0 || overlap < 0 || overlap >= size) {
        throw std::invalid_argument("Invalid tile stride");
    }
    return size >= extent ? 1 : 2 + size_t(extent - size - 1) / (size - overlap);
}

} // namespace

Windows::Windows(int width, int height, Grid grid)
    : right_(width), bottom_(height), grid_(grid), nx_(count(width, grid.width, grid.overlap_x)),
      ny_(count(height, grid.height, grid.overlap_y)) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Empty tile source");
    }
    if (nx_ > grid.limit / ny_) {
        throw std::length_error("Tile budget");
    }
    grid_.width = std::min(right_, grid.width);
    grid_.height = std::min(bottom_, grid.height);
}

Window Windows::operator[](size_t i) const {
    if (i >= size()) {
        throw std::out_of_range("Tile index");
    }
    const auto x = i % nx_, y = i / nx_;
    const auto left =
        x + 1 == nx_ ? right_ - grid_.width : int(x * (grid_.width - grid_.overlap_x));
    const auto top =
        y + 1 == ny_ ? bottom_ - grid_.height : int(y * (grid_.height - grid_.overlap_y));
    return {left, top, grid_.width, grid_.height};
}

} // namespace didpix::predict
