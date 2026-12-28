#pragma once

/// @file
/// @brief Deterministic image-to-tensor packing and calibration patterns.

#include <didpix/img/view.hpp>
#include <array>
#include <didpix/tensor/view.hpp>

namespace didpix::img {

/// Place channels last or first within each output image.
enum class Axes : std::uint8_t { hwc, chw };

/// Select input channels and apply sample * scale + bias in output order.
/// Channel repetition and alpha removal are explicit. Scales use raw units.
struct Channel {
    int index;
    float scale = 1, bias = 0;
};

/// Write compact f32 HWC/CHW or NHWC/NCHW, one image per batch item.
/// No intermediate image or tensor. Discard output on cancellation.
void prepare(std::span<const View> images, const tensor::Writable &output, Axes axes,
             std::span<const Channel> order, const std::stop_token &stop = {});

/// RGB calibration ramp with asymmetric corner markers. Red increases
/// horizontally, green vertically, blue alternates on an 8 by 8 grid.
void calibration(Writable output);

} // namespace didpix::img
