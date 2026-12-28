#pragma once

/// @file
/// @brief Geometric image resampling and corresponding pixel-edge transforms.

#include <didpix/img/view.hpp>
#include <didpix/geo/maps.hpp>
#include <array>

namespace didpix::img {

/// Choose how source pixels contribute to a destination sample.
enum class Sample : std::uint8_t { nearest, linear, cubic, area, lanczos };

/// Specify how to extend the source beyond its image bounds.
enum class Border : std::uint8_t { constant, replicate, reflect };

/// Constant border values in stored channel order.
using Fill = std::array<double, 4>;

/// Returned maps use continuous pixel edges for accompanying geometry.
/// Exact nearest resize and letterbox require all sides below 32767.
/// For a zero-copy crop use View::roi and geo::crop.
geo::Map2 resize(View source, Writable dest, Sample sample = Sample::linear);

/// Fit the image and return the exact rounded size and placement used.
geo::Padding letterbox(View source, Writable dest, Fill fill = {}, Sample sample = Sample::linear);

/// Position the source at the given left and top offsets within the destination.
geo::Map2 pad(View source, Writable dest, int left, int top, Border border = Border::constant,
              Fill fill = {});

/// Reflect pixels and return the matching transform for accompanying geometry.
geo::Map2 flip(View source, Writable dest, bool horizontal, bool vertical);

/// Apply EXIF orientation 1..8 supplied by the caller. 5..8 exchange axes.
geo::Map2 orient(View source, Writable dest, int orientation);

/// Forward edge-space homography, including geo::rotate. Reject horizons
/// across destination sample centers, area sampling and sides >= 32767.
void warp(View source, Writable dest, const geo::Map2 &map, Sample sample = Sample::linear,
          Border border = Border::constant, Fill fill = {});

} // namespace didpix::img
