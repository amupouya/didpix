#pragma once

/// @file
/// @brief Resolved image operations, placement evidence and tensor preprocessing.

#include <didpix/pipe/map.hpp>
#include <didpix/img/blend.hpp>
#include <didpix/img/hist.hpp>
#include <didpix/img/morph.hpp>
#include <didpix/img/prep.hpp>
#include <didpix/img/tone.hpp>
#include <didpix/img/warp.hpp>
#include <didpix/tensor/cast.hpp>
#include <didpix/tensor/quant.hpp>
#include <variant>

namespace didpix::pipe {

/// Output dimensions come from the destination view. Offsets are in pixels.
struct Crop {
    int left, top;
};

struct Resize {};

struct Letterbox {};

struct Pad {
    int left, top;
};

struct Reflect {
    bool horizontal, vertical;
};

struct Orient {
    int exif;
};

/// Forward map in edge coordinates, including affine and perspective transforms.
struct Project {
    geo::Map2 map;
};

using Warp = std::variant<Crop, Resize, Letterbox, Pad, Reflect, Orient, Project>;

enum class Plane { color, categorical, validity };

struct Sampling {
    img::Sample method = img::Sample::linear;
    img::Border border = img::Border::constant;
    img::Fill fill = {};
};

/// Each invocation executes one sampling step. Categorical and validity planes
/// require single-channel integer storage and nearest-neighbor sampling.
[[nodiscard]] Placement transform(img::View source, img::Writable dest, const Warp &warp,
                                  Sampling sampling = {}, Plane plane = Plane::color,
                                  std::stop_token stop = {});

struct Color {};

struct Tone {
    std::vector<img::Curve> curves;
};

struct Saturation {
    double factor;
};

struct Blur {
    int size;
    double sigma = 0;
};

struct Sharpen {
    int size;
    double amount = 1, sigma = 0;
};

struct Threshold {
    img::Threshold method;
    double cutoff = 0;
    bool invert = false;
};

struct Equalize {};

struct Canny {
    double low, high;
    int aperture = 3;
    bool l2 = true;
};

struct Morphology {
    img::Morph operation;
    int width, height;
    img::Element element = img::Element::rect;
    int iterations = 1;
};

using Effect =
    std::variant<Color, Tone, Saturation, Blur, Sharpen, Threshold, Equalize, Canny, Morphology>;

/// Color conversion uses the source and destination format tags. Only a
/// threshold operation returns an effective cutoff, including automatic thresholds.
[[nodiscard]] std::optional<double> effect(img::View source, img::Writable dest,
                                           const Effect &operation, std::stop_token stop = {});

struct Donor {
    Origin origin;
    img::View image;
    int left, top;
};

enum class Overlap { reject, last_wins };

struct Region {
    Origin origin;
    geo::XYXY support;
    double weight;
};

/// Copy the base once, then place whole donor views in declaration order.
/// Returned witnesses are ordered back to front. Inputs may not alias the destination.
[[nodiscard]] std::vector<Region> mosaic(Origin origin, img::View base, img::Writable dest,
                                         std::span<const Donor> donors, Overlap overlap,
                                         std::size_t limit = 1024, std::stop_token stop = {});

/// Blend equal-sized inputs. Both source witnesses retain their exact contribution.
[[nodiscard]] std::array<Region, 2> mix(Origin first, img::View base, Origin second,
                                        img::View donor, img::Writable dest, double weight);

/// Paint a supplied run mask and report whether the covered pixels became opaque.
[[nodiscard]] bool occlude(img::View base, img::Writable dest, const mask::Runs &mask,
                           img::Paint paint, std::stop_token stop = {});

struct Packing {
    img::Axes axes;
    std::vector<img::Channel> channels;
};

/// Pack and normalize one or more aligned images directly into caller-owned f32 storage.
void pack(std::span<const img::View> inputs, const tensor::Writable &output, const Packing &packing,
          std::stop_token stop = {});

struct Cast {
    tensor::Overflow overflow = tensor::Overflow::reject;
};

struct Quantization {
    std::vector<double> scales;
    std::vector<std::int64_t> zeros = {};
    std::optional<std::ptrdiff_t> axis = {};
    bool decode = false;
};

using Conversion = std::variant<Cast, Quantization>;

/// Apply a resolved numeric conversion. Return the actual destination dtype.
[[nodiscard]] tensor::DType convert(const tensor::View &source, const tensor::Writable &dest,
                                    const Conversion &conversion, std::stop_token stop = {});

} // namespace didpix::pipe
