#include <didpix/pipe/run.hpp>
#include <limits>

namespace didpix::pipe {

namespace {

void unary(Call call) {
    if (call.inputs.size() != 1 || call.outputs.size() != 1) {
        throw std::invalid_argument("Expected one input and one output");
    }
}

tensor::View read(const Read &input, tensor::DType dtype) {
    if (tensor::width(dtype) != input.layout.item) {
        throw std::invalid_argument("Incorrect input element width");
    }
    return {input.bytes, dtype, tensor::Layout(input.layout.shape)};
}

tensor::Writable write(Write &output, tensor::DType dtype) {
    if (tensor::width(dtype) != output.layout.item) {
        throw std::invalid_argument("Incorrect output element width");
    }
    output.layout.dynamic = false;
    return {output.bytes, dtype, tensor::Layout(output.layout.shape)};
}

Crop resolved_crop(const Resolved &choices, size_t index, img::Writable output) {
    const auto &choice = std::get<CropChoice>(choices.draws.at(index).value);
    const auto &window = choice.window;
    if (!window || window->width != static_cast<unsigned>(output.cols()) ||
        window->height != static_cast<unsigned>(output.rows()) ||
        window->x > std::numeric_limits<int>::max() ||
        window->y > std::numeric_limits<int>::max()) {
        throw std::invalid_argument("Recorded crop does not fit the requested output");
    }
    return {static_cast<int>(window->x), static_cast<int>(window->y)};
}

} // namespace

Kernel image_kernel(img::Format format, tensor::DType dtype, Warp warp, Sampling sampling,
                    Plane plane, std::optional<size_t> crop_draw) {
    if (crop_draw && !std::holds_alternative<Crop>(warp)) {
        throw std::invalid_argument("Crop draw supplied for a different operation");
    }
    return [=](Call call) {
        unary(call);
        auto &output = call.outputs.front();
        const img::View source(read(call.inputs.front(), dtype), format);
        const img::Writable dest(write(output, dtype), format);
        const auto operation =
            crop_draw ? Warp(resolved_crop(call.choices, *crop_draw, dest)) : warp;
        output.placement = transform(source, dest, operation, sampling, plane, call.stop);
    };
}

Kernel effect_kernel(img::Format source, img::Format target, tensor::DType dtype,
                     Effect operation) {
    return [source, target, dtype, operation = std::move(operation)](Call call) {
        unary(call);
        (void)effect({read(call.inputs.front(), dtype), source},
                     {write(call.outputs.front(), dtype), target}, operation, call.stop);
    };
}

Kernel pack_kernel(img::Format format, tensor::DType dtype, Packing packing) {
    return [format, dtype, packing = std::move(packing)](Call call) {
        if (call.inputs.empty() || call.outputs.size() != 1) {
            throw std::invalid_argument("Expected images and one packed output");
        }
        std::vector<img::View> images;
        images.reserve(call.inputs.size());
        for (const auto &input : call.inputs) {
            images.emplace_back(read(input, dtype), format);
        }
        pack(images, write(call.outputs.front(), tensor::DType::f32), packing, call.stop);
    };
}

Kernel convert_kernel(tensor::DType source, tensor::DType target, Conversion conversion) {
    return [source, target, conversion = std::move(conversion)](Call call) {
        unary(call);
        (void)convert(read(call.inputs.front(), source), write(call.outputs.front(), target),
                      conversion, call.stop);
    };
}

Augmented annotate(const Product &product, std::span<const Label> input, ann::SchemaVersion schema,
                   const ann::Policy &policy, const ann::Skeleton *mirror, LabelLimits limits) {
    if (!product.placement) {
        throw std::invalid_argument("Missing image mapping evidence");
    }
    auto rows = labels(input, *product.placement, mirror, limits);
    auto decisions = evaluate(rows, schema, policy, limits);
    return {std::move(rows), std::move(decisions)};
}

} // namespace didpix::pipe
