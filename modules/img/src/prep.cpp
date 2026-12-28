#include <didpix/img/prep.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/tensor/cast.hpp>
#include <cmath>
#include <cstring>

namespace didpix::img {

namespace {

template <class T>
void pack(View a, std::byte *out, Axes axes, std::span<const Channel> order,
          const std::stop_token &stop) {
    const std::size_t n = channels(a.format()), w = a.cols(), plane = w * a.rows();
    // Select strides once. Normalization and channel reordering write directly
    // to the requested layout, including repeated channels and padded input.
    const auto pixel_step = axes == Axes::chw ? 1 : order.size();
    const auto channel_step = axes == Axes::chw ? plane : 1;
    for (int y = 0; y < a.rows(); ++y) {
        tensor::checkpoint(stop);
        const auto *row = a.row(y).data();
        for (std::size_t x = 0; x < w; ++x) {
            auto *pixel = out + (y * w + x) * pixel_step * sizeof(float);
            for (std::size_t c = 0; c < order.size(); ++c) {
                const auto [i, scale, bias] = order[c];
                const float value = tensor::load<T>(row + (x * n + i) * sizeof(T)) * scale + bias;
                std::memcpy(pixel + c * channel_step * sizeof(float), &value, sizeof(value));
            }
        }
    }
}

} // namespace

void prepare(std::span<const View> list, const tensor::Writable &out, Axes axes,
             std::span<const Channel> order, const std::stop_token &stop) {
    if (list.empty() || order.empty() || order.size() > 4 || out.dtype() != DType::f32 ||
        (axes != Axes::hwc && axes != Axes::chw)) {
        throw std::invalid_argument("Invalid image batch or output");
    }
    const std::size_t h = list.front().rows(), w = list.front().cols(), c = order.size();
    auto shape = axes == Axes::chw ? tensor::Shape{c, h, w} : tensor::Shape{h, w, c};
    if (list.size() != 1 || out.layout().rank() == 4) {
        shape.insert(shape.begin(), list.size());
    }
    if (shape != out.layout().shape()) {
        throw std::invalid_argument("Tensor axis or batch mismatch");
    }
    auto data = out.flat();
    buf::disjoint(data, order);
    buf::disjoint(data, list);
    for (auto a : list) {
        if (a.rows() != list.front().rows() || a.cols() != list.front().cols() ||
            a.format() != list.front().format() || a.dtype() != list.front().dtype()) {
            throw std::invalid_argument("Mixed image batch");
        }
        buf::disjoint(a.bytes(), data);
    }
    for (auto ch : order) {
        if (ch.index < 0 || ch.index >= channels(list.front().format()) ||
            !std::isfinite(ch.scale) || !std::isfinite(ch.bias)) {
            throw std::invalid_argument("Invalid normalization channel");
        }
    }
    // Every image has the same validated input type.
    auto fn = pack<float>;
    if (list.front().dtype() == DType::u8) {
        fn = pack<std::uint8_t>;
    } else if (list.front().dtype() == DType::u16) {
        fn = pack<std::uint16_t>;
    }
    for (auto a : list) {
        fn(a, data.data(), axes, order, stop);
        data = data.subspan(h * w * c * sizeof(float));
    }
}

void calibration(Writable b) {
    if (b.format() != Format::rgb || b.dtype() != DType::u8 || b.cols() < 8 || b.rows() < 8) {
        throw std::invalid_argument("Calibration requires at least 8x8 RGB8");
    }
    for (int y = 0; y < b.rows(); ++y) {
        auto row = b.row(y);
        for (int x = 0; x < b.cols(); ++x) {
            row[3 * x] = std::byte(255LL * x / (b.cols() - 1));
            row[3 * x + 1] = std::byte(255LL * y / (b.rows() - 1));
            row[3 * x + 2] = std::byte(((8LL * x / b.cols() + 8LL * y / b.rows()) % 2) * 255);
        }
    }
    b.row(0)[2] = std::byte{32};
    b.row(0).back() = std::byte{96};
    b.row(b.rows() - 1)[2] = std::byte{160};
    b.row(b.rows() - 1).back() = std::byte{224};
}

} // namespace didpix::img
