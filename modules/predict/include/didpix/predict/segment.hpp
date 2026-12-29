#pragma once

/// @file
/// @brief Binary and prototype masks with bounded scanline output and source sampling.

#include <didpix/predict/classify.hpp>
#include <didpix/mask/runs.hpp>
#include <didpix/pipe/map.hpp>

namespace didpix::predict {
struct Cut {
    Activation activation;
    double threshold;
    size_t max_runs = 1u << 20;
};

/// Threshold ZYX values in scan order, including equality.
[[nodiscard]] mask::Runs segment(std::span<const float> values, mask::Shape shape, Cut cut,
                                 std::stop_token stop = {});
/// Mix one retained instance's coefficients with [cells,channels]
/// prototypes. No dense intermediate mask is allocated.
[[nodiscard]] mask::Runs instance(Matrix prototypes, std::span<const float> weights,
                                  mask::Shape shape, Cut cut, std::stop_token stop = {});
/// Sample model cells at supported source pixel centers inside the requested
/// source window. Return source-sized sparse runs, excluding unknown pixels.
[[nodiscard]] mask::Runs restore_mask(const mask::Runs &model, const pipe::Path &path,
                                      mask::Window window, size_t max_runs,
                                      std::stop_token stop = {});
} // namespace didpix::predict
