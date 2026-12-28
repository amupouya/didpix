#pragma once

#include <didpix/img/view.hpp>

namespace didpix::img {

enum class Morph : std::uint8_t { erode, dilate, open, close, gradient, top_hat, black_hat };

enum class Element : std::uint8_t { rect, cross, ellipse };

/// Per-channel min/max morphology with neutral outside values. Centered
/// odd element sides up to 255. Iterations repeat each primitive stage.
void morph(View source, Writable dest, Morph op, int width, int height,
           Element element = Element::rect, int iterations = 1);

} // namespace didpix::img
