#include <didpix/pipe/image.hpp>

namespace didpix::pipe {

void pack(std::span<const img::View> inputs, const tensor::Writable &output, const Packing &packing,
          std::stop_token stop) {
    img::prepare(inputs, output, packing.axes, packing.channels, stop);
}

tensor::DType convert(const tensor::View &source, const tensor::Writable &dest,
                      const Conversion &conversion, std::stop_token stop) {
    // Borrow per-axis coefficients only for this call. The recipe owns their storage.
    if (const auto cast = std::get_if<Cast>(&conversion)) {
        tensor::cast(source, dest, cast->overflow, stop);
    } else {
        const auto &op = std::get<Quantization>(conversion);
        const tensor::Quant params{op.scales, op.zeros, op.axis};
        if (op.decode) {
            tensor::dequantize(source, dest, params, stop);
        } else {
            tensor::quantize(source, dest, params, stop);
        }
    }
    return dest.dtype();
}

} // namespace didpix::pipe
