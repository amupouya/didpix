#pragma once

#include <didpix/img/view.hpp>
#include <didpix/mask/dense.hpp>
#include <didpix/mask/runs.hpp>
#include <array>

namespace didpix::img {

/// Per-channel interpolation, including any alpha channel. Weight in [0,1].
void blend(View a, View b, Writable dest, double weight);
void difference(View a, View b, Writable dest);

/// Straight RGBA/BGRA foreground over matching opaque RGB/BGR u8.
void over(View background, View foreground, Writable dest);

/// Overlay a constant in storage order on gray or RGB/BGR u8. Opacity
/// 255 replaces selected pixels. No dense expansion of run input.
/// Discard partial output on cancellation or invalid dense mask bytes.
struct Paint {
    std::array<std::uint8_t, 3> color;
    std::uint8_t opacity = 255;
};

void paint(View source, Writable dest, const mask::Runs &area, Paint ink,
           const std::stop_token &stop = {});
void paint(View source, Writable dest, const mask::Dense &area, Paint ink,
           const std::stop_token &stop = {});

} // namespace didpix::img
