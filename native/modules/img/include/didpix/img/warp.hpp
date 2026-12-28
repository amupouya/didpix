#pragma once
#include <didpix/img/view.hpp>
#include <didpix/geo/maps.hpp>
#include <array>
namespace didpix::img {

enum class Sample { nearest, linear, cubic, area, lanczos };
enum class Border { constant, replicate, reflect };
using Fill = std::array<double, 4>;
/// Returned maps use continuous pixel edges for accompanying geometry.
/// For a zero-copy crop use View::roi and geo::crop.
geo::Map2 resize(View source, Writable dest, Sample sample = Sample::linear);
geo::Padding letterbox(View source, Writable dest, Fill fill = {}, Sample sample = Sample::linear);
geo::Map2 pad(View source, Writable dest, int left, int top, Border border = Border::constant,
              Fill fill = {});
geo::Map2 flip(View source, Writable dest, bool horizontal, bool vertical);
/// Apply EXIF orientation 1..8 supplied by the caller. 5..8 exchange axes.
geo::Map2 orient(View source, Writable dest, int orientation);
/// Forward edge-space homography, including geo::rotate. Reject horizons
/// across destination sample centers, area sampling and sides >= 32767.
void warp(View source, Writable dest, const geo::Map2 &map, Sample sample = Sample::linear,
          Border border = Border::constant, Fill fill = {});
} // namespace didpix::img
