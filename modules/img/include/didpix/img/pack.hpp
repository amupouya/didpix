#pragma once

/// @file
/// @brief Stream aligned images into an explicitly typed model input.

#include <didpix/img/prep.hpp>
#include <didpix/tensor/quant.hpp>
#include <functional>

namespace didpix::img {

/// Return one image at a time in batch order. Its pixels need only survive
/// until the next call. No image may alias the destination. The producer
/// must leave the descriptors and coefficient spans immutable.
using ImageAt = std::function<View(std::size_t)>;

/// Write compact NHWC or NCHW. Format, extent and input dtype must agree.
/// Normalize to float first, then cast to f16/bf16/f32/f64 or quantize
/// directly into the destination. Integer output requires explicit scales.
/// The caller discards the batch if the producer fails or execution stops.
void pack_batch(const tensor::Writable &output, Format format, Axes axes,
                std::span<const Channel> order, const ImageAt &image,
                std::optional<tensor::Quant> quant = {}, std::stop_token stop = {});

} // namespace didpix::img
