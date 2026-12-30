#include <didpix/img/pack.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/tensor/cast.hpp>
#include <didpix/tensor/encode.hpp>
#include <cmath>
#include <cstring>

namespace didpix::img {
namespace {

struct Batch {
    std::span<std::byte> bytes;
    Format format;
    Axes axes;
    std::span<const Channel> order;
    size_t count, height, width;

    void check(View view, DType type) const {
        if (view.format() != format || view.dtype() != type || size_t(view.rows()) != height ||
            size_t(view.cols()) != width) {
            throw std::invalid_argument("Mixed image batch");
        }
        buf::disjoint(view.bytes(), bytes);
    }
};

Batch bind_batch(const tensor::Writable &output, Format format, Axes axes,
                 std::span<const Channel> order, bool single) {
    const auto &shape = output.layout().shape();
    if ((axes != Axes::hwc && axes != Axes::chw) || order.empty() || order.size() > 4 ||
        (shape.size() != 4 && !(single && shape.size() == 3)) || !output.layout().size()) {
        throw std::invalid_argument("Invalid image batch or output");
    }
    const size_t base = shape.size() - 3;
    const auto spatial = base + (axes == Axes::chw);
    if (shape[base + (axes == Axes::hwc ? 2 : 0)] != order.size()) {
        throw std::invalid_argument("Tensor channel count mismatch");
    }
    auto bytes = output.flat();
    buf::disjoint(bytes, order);
    const int n = channels(format);
    for (const auto &ch : order) {
        if (ch.index < 0 || ch.index >= n || !std::isfinite(ch.scale) || !std::isfinite(ch.bias)) {
            throw std::invalid_argument("Invalid normalization channel");
        }
    }
    return {bytes, format, axes, order, base ? shape[0] : 1, shape[spatial], shape[spatial + 1]};
}

// The destination's validated shape bounds every pixel and channel offset.
// Select the input and output types outside the pixel loop.
template <class T, class Encode>
void pack(const Batch &batch, size_t index, View image, const Encode &encode,
          const std::stop_token &stop) {
    const size_t n = channels(batch.format), plane = batch.width * batch.height;
    const auto pixel_step = batch.axes == Axes::chw ? 1 : batch.order.size();
    const auto channel_step = batch.axes == Axes::chw ? plane : 1;
    auto *out = batch.bytes.data() + index * (batch.bytes.size() / batch.count);
    for (int y = 0; y < image.rows(); ++y) {
        tensor::checkpoint(stop);
        const auto *row = image.row(y).data();
        for (size_t x = 0; x < batch.width; ++x) {
            const size_t pixel = (y * batch.width + x) * pixel_step;
            for (size_t c = 0; c < batch.order.size(); ++c) {
                const auto i = batch.order[c].index;
                const auto sample = tensor::load<T>(row + (x * n + i) * sizeof(T));
                const auto result = encode(sample, index, y, x, c);
                std::memcpy(out + (pixel + c * channel_step) * sizeof(result), &result,
                            sizeof(result));
            }
        }
    }
}

template <bool prechecked, class Encode>
void consume(const Batch &batch, const ImageAt &image, View view, const Encode &encode,
             const std::stop_token &stop) {
    const auto type = view.dtype();
    auto fn = pack<float, Encode>;
    if (type == DType::u8) {
        fn = pack<std::uint8_t, Encode>;
    } else if (type == DType::u16) {
        fn = pack<std::uint16_t, Encode>;
    }
    for (size_t i = 0; i < batch.count; ++i) {
        if (i) {
            tensor::checkpoint(stop);
            view = image(i);
        }
        if constexpr (!prechecked) {
            batch.check(view, type);
        }
        fn(batch, i, view, encode, stop);
    }
}

template <bool prechecked = false, class Encode>
void stream(const Batch &batch, const ImageAt &image, const Encode &encode,
            const std::stop_token &stop, bool channel_only = false) {
    tensor::checkpoint(stop);
    const auto first = image(0);
    const auto normalize = [&](float sample, size_t i, size_t y, size_t x, size_t c) {
        const auto channel = batch.order[c];
        const float value = sample * channel.scale + channel.bias;
        return encode(value, i, y, x, c);
    };
    using Code = decltype(normalize(0, 0, 0, 0, 0));
    if constexpr (std::is_integral_v<Code>) {
        // With a shared or per-channel scale each byte has exactly one code.
        // Amortize the table across the batch. Keep tiny inputs on the scalar path.
        if (first.dtype() == DType::u8 && channel_only &&
            batch.count * batch.height * batch.width >= 1024) {
            Code table[4][256];
            for (size_t c = 0; c < batch.order.size(); ++c) {
                for (size_t sample = 0; sample < 256; ++sample) {
                    table[c][sample] = normalize(sample, 0, 0, 0, c);
                }
            }
            const auto lookup = [&](std::uint8_t sample, size_t, size_t, size_t, size_t c) {
                return table[c][sample];
            };
            return consume<prechecked>(batch, image, first, lookup, stop);
        }
    }
    consume<prechecked>(batch, image, first, normalize, stop);
}

template <class T>
struct Floating {
    T operator()(float value, size_t, size_t, size_t, size_t) const {
        if constexpr (std::is_same_v<T, tensor::F16>) {
            return tensor::half(value);
        } else if constexpr (std::is_same_v<T, tensor::BF16>) {
            return tensor::bfloat(value);
        } else {
            return value;
        }
    }
};

// One active coefficient stride, in N,Y,X,C order. A shared scale has none.
std::array<size_t, 4> coefficient_steps(tensor::Quant params, Axes axes) {
    std::array<size_t, 4> steps{};
    if (params.axis) {
        const auto axis = tensor::axis(*params.axis, 4);
        constexpr size_t chw[]{0, 3, 1, 2};
        steps[axes == Axes::chw ? chw[axis] : axis] = 1;
    }
    return steps;
}

} // namespace

void pack_batch(const tensor::Writable &output, Format format, Axes axes,
                std::span<const Channel> order, const ImageAt &image,
                std::optional<tensor::Quant> quant, std::stop_token stop) {
    if (!image) {
        throw std::invalid_argument("Missing image producer");
    }
    const auto batch = bind_batch(output, format, axes, order, false);
    tensor::visit(output.dtype(), [&]<class T> {
        if constexpr (std::is_integral_v<T> && sizeof(T) <= 4) {
            if (!quant) {
                throw std::invalid_argument("Missing quantization parameters");
            }
            const tensor::Quantizer<T> code(output, *quant);
            const auto steps = coefficient_steps(*quant, axes);
            stream(
                batch, image,
                [&](float value, size_t i, size_t y, size_t x, size_t c) {
                    return code(value, i * steps[0] + y * steps[1] + x * steps[2] + c * steps[3]);
                },
                stop, !quant->axis || steps[3]);
        } else if constexpr (std::is_floating_point_v<T> || std::is_same_v<T, tensor::F16> ||
                             std::is_same_v<T, tensor::BF16>) {
            if (quant) {
                throw std::invalid_argument("Unexpected quantization for floating output");
            }
            stream(batch, image, Floating<T>{}, stop);
        } else {
            throw std::invalid_argument("Unsupported image tensor type");
        }
    });
}

void prepare(std::span<const View> list, const tensor::Writable &out, Axes axes,
             std::span<const Channel> order, const std::stop_token &stop) {
    if (list.empty() || out.dtype() != DType::f32) {
        throw std::invalid_argument("Expected images and floating-point output");
    }
    const auto batch = bind_batch(out, list.front().format(), axes, order, list.size() == 1);
    if (batch.count != list.size()) {
        throw std::invalid_argument("Tensor batch mismatch");
    }
    buf::disjoint(batch.bytes, list);
    // A materialized list can reject any invalid member before the first write.
    for (auto image : list) {
        batch.check(image, list.front().dtype());
    }
    stream<true>(batch, [&](size_t i) { return list[i]; }, Floating<float>{}, stop);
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
