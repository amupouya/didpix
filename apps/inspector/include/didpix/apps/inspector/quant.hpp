#pragma once

/// @file
/// @brief Classify explicit quantization evidence without guessing missing coefficients.

#include <didpix/model/inspect.hpp>

namespace didpix::apps::inspector {

enum class QuantState { known, unresolved, invalid };

struct Quant {
    size_t index;
    QuantState state;
    bool scale_missing, zero_missing, axis_missing;
};

/// Index into Report::quantization. Omitted optional zero points stay omitted.
/// This describes coefficient evidence, not runtime kernel support.
[[nodiscard]] std::vector<Quant> quant(const model::Report &report, std::stop_token stop = {});

} // namespace didpix::apps::inspector
