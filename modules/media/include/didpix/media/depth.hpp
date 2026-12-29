#pragma once

/// @file
/// @brief Raw depth planes and paired color samples with explicit physical units.

#include <didpix/media/probe.hpp>
#include <didpix/scene/depth.hpp>
#include <didpix/tensor/view.hpp>

namespace didpix::media {

using DepthModel = decltype(scene::Depth::model);

/// A color observation can have its own resolution, sensor and timestamp.
/// Registration and the interpretation of depth remain scene operations.
struct ColorSample {
    scene::Source source;
    tensor::Tensor rgb;
};

struct DepthFrame {
    scene::Source source;
    tensor::Tensor raw;
    DepthModel model = scene::Relative{};
    std::vector<std::uint8_t> valid = {};
    std::vector<float> confidence = {};
    std::optional<ColorSample> color = {};

    /// Borrow raw measurements without synthesizing metric depth.
    [[nodiscard]] scene::Depth view() const &;
    scene::Depth view() const && = delete;
};

/// Decode one grayscale PNG, TIFF page or numeric HW NPY. No normalization,
/// implicit orientation correction or unit assumption is applied.
[[nodiscard]] DepthFrame read_depth_plane(io::Reader input, scene::Source source,
                                          DepthModel model = scene::Relative{},
                                          std::size_t page = 0, const Limits &limits = {});

/// Read or write an NPZ with source[3], model[4] and raw[H,W]. Optional
/// arrays are valid (u8), confidence (f32), rgb (HWC) and color_source[3].
/// Model tags 0, 1, 2 mean relative, metric and stereo disparity respectively.
[[nodiscard]] DepthFrame read_depth(io::Reader input, const Limits &limits = {});

/// Encode the depth values together with the declared measurement metadata.
[[nodiscard]] Bytes encode_depth(const DepthFrame &frame, const Limits &limits = {});

} // namespace didpix::media
