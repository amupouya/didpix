#include <didpix/apps/probe/geometry.hpp>
#include <algorithm>
#include <climits>

namespace didpix::apps::probe {

namespace {
void validate(geo::Extent2 e) {
    if (!e.width || !e.height || e.width > INT_MAX / 3 || e.height > INT_MAX) {
        throw std::invalid_argument("Invalid RGB extent");
    }
}

unsigned rounded(uint64_t product, unsigned divisor) {
    auto n = (product + divisor / 2) / divisor;
    if (n > INT_MAX) {
        throw std::length_error("Center resize exceeds backend range");
    }
    return unsigned(n);
}
} // namespace

Geometry geometry(geo::Extent2 a, geo::Extent2 b, Mode mode) {
    validate(a);
    validate(b);
    if (mode == Mode::stretch) {
        return {mode, a, b, b, 0, 0, geo::resize(a, b)};
    }
    if (mode == Mode::letterbox) {
        auto fit = geo::letterbox(a, b);
        return {mode, a, b, fit.resized, int(fit.left), int(fit.top), fit.map};
    }
    if (mode != Mode::center) {
        throw std::invalid_argument("Unknown resize mode");
    }
    auto r = b;
    auto horizontal = uint64_t(a.width) * b.height, vertical = uint64_t(a.height) * b.width;
    if (horizontal > vertical) {
        r.width = rounded(horizontal, a.height);
    } else {
        r.height = rounded(vertical, a.width);
    }
    validate(r);
    int x = -int((r.width - b.width) / 2), y = -int((r.height - b.height) / 2);
    return {
        mode, a, b, r, x, y, geo::then(geo::resize(a, r), geo::translate({double(x), double(y)}))};
}

tensor::Tensor render(img::View source, geo::Extent2 out, Mode mode, img::Sample kernel,
                      size_t limit, std::stop_token stop) {
    tensor::checkpoint(stop);
    if (source.format() != img::Format::rgb || source.dtype() != tensor::DType::u8) {
        throw std::invalid_argument("Expected RGB8 target");
    }
    auto g = geometry({unsigned(source.cols()), unsigned(source.rows())}, out, mode);
    tensor::Tensor result(tensor::DType::u8, {out.height, out.width, 3}, limit);
    img::Writable dest(result.write(), img::Format::rgb);
    if (mode == Mode::letterbox) {
        img::letterbox(source, dest, {}, kernel);
    } else if (g.x == 0 && g.y == 0 && g.resized.width == out.width &&
               g.resized.height == out.height) {
        img::resize(source, dest, kernel);
    } else {
        tensor::Tensor tmp(tensor::DType::u8, {g.resized.height, g.resized.width, 3},
                           limit - dest.bytes().size());
        img::Writable scaled(tmp.write(), img::Format::rgb);
        img::resize(source, scaled, kernel);
        auto roi = scaled.roi(-g.x, -g.y, dest.cols(), dest.rows());
        for (int y = 0; y < dest.rows(); ++y) {
            tensor::checkpoint(stop);
            std::ranges::copy(roi.row(y), dest.row(y).begin());
        }
    }
    tensor::checkpoint(stop);
    return result;
}

} // namespace didpix::apps::probe
