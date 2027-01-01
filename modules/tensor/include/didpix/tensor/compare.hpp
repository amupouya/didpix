#pragma once

/// @file
/// @brief Finite-value statistics and elementwise comparison against a reference.

#include <didpix/tensor/view.hpp>
#include <optional>

namespace didpix::tensor {

/// Statistics over finite values. Empty summaries have no numeric fields.
struct Stats {
    std::size_t finite = 0, nan = 0, positive_inf = 0, negative_inf = 0;
    std::optional<long double> minimum, maximum, mean, stddev;
};

/// One pass over a tensor or a selected slice. Standard deviation is population-based.
[[nodiscard]] Stats stats(const View &source, const std::stop_token &stop = {});

/// Absolute and relative error allowances with an explicit rule for paired NaNs.
struct Tolerance {
    double absolute = 0, relative = 0;
    bool equal_nan = false;
};

/// The first mismatch is a logical row-major index, independent of strides.
/// Error summaries include all finite pairs, even pairs within tolerance.
/// For two uint8 views with at most UINT64_MAX / 255 elements, the mean
/// uses the exact integer distance sum followed by a single division.
/// With no finite pairs both error magnitudes are zero.
struct Difference {
    std::size_t count = 0, mismatches = 0, finite_pairs = 0;
    std::optional<std::size_t> first;
    long double max_abs = 0, mean_abs = 0;
};

/// Equal shapes, possibly different types. Finite values pass when
/// abs(actual-reference) <= absolute + relative * abs(reference).
/// Infinities match only with equal sign. No implicit broadcasting.
[[nodiscard]] Difference compare(const View &actual, const View &reference,
                                 Tolerance tolerance = {}, const std::stop_token &stop = {});

} // namespace didpix::tensor
