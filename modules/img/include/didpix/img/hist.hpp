#pragma once

#include <didpix/img/view.hpp>
#include <array>

namespace didpix::img {

using Histogram = std::array<std::uint64_t, 256>;

/// Exact counts for one stored u8 channel, even above 2^24 samples.
[[nodiscard]] Histogram histogram(View source, int channel = 0);

enum class Threshold : std::uint8_t { fixed, otsu, triangle };

/// Gray u8, strictly greater than the returned cutoff maps to 255 unless inverted.
double threshold(View source, Writable dest, Threshold method, double cutoff = 0,
                 bool invert = false);

/// Local mean or Gaussian weighted mean minus offset. Odd window >= 3.
void adaptive(View source, Writable dest, int window, double offset, bool gaussian = true,
              bool invert = false);
void equalize(View source, Writable dest);

/// Gray u8/u16. Limit temporary lookup storage to 64 MiB per invocation.
void clahe(View source, Writable dest, double clip, int tiles_x = 8, int tiles_y = 8);

} // namespace didpix::img
