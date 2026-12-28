#pragma once

/// @file
/// @brief Morphological image operations and structuring elements.

#include <didpix/img/view.hpp>

namespace didpix::img {

/// Choose the morphological operation applied to the neighborhood.
enum class Morph : std::uint8_t { erode, dilate, open, close, gradient, top_hat, black_hat };

/// Specify the footprint of the structuring element.
enum class Element : std::uint8_t { rect, cross, ellipse };

/// Per-channel min/max morphology with neutral outside values. Centered
/// odd element sides up to 255. Iterations repeat each primitive stage.
void morph(View source, Writable dest, Morph op, int width, int height,
           Element element = Element::rect, int iterations = 1);

} // namespace didpix::img
