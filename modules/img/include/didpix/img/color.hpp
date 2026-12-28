#pragma once

/// @file
/// @brief Color-space transformations with explicit channel ordering.

#include <didpix/img/view.hpp>

namespace didpix::img {

/// Convert between gray, RGB/BGR, straight-alpha RGBA/BGRA, HSV, Lab and
/// YCrCb. Missing alpha is opaque. HSV and Lab support u8 and f32 only.
/// Uses OpenCV's native ranges (e.g. hue [0,180) for u8, degrees for f32).
void color(View source, Writable dest);

} // namespace didpix::img
