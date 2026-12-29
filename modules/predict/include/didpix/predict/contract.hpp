#pragma once

/// @file
/// @brief Explicit port interpretations and caller-owned floating-point decoding buffers.

#include <didpix/model/signature.hpp>
#include <didpix/tensor/view.hpp>
#include <didpix/tensor/quant.hpp>

#include <map>

namespace didpix::predict {
struct Meaning {
    std::string name, role, axes;
};

/// Match every named port exactly once. Axes are unique single-byte labels.
/// The returned role maps are suitable for binding and session creation.
struct Contract {
    std::map<std::string, std::string> inputs, outputs;
};

[[nodiscard]] Contract describe(const model::Signature &signature, std::span<const Meaning> inputs,
                                std::span<const Meaning> outputs);
/// Convert a potentially strided result to caller-owned row-major storage.
/// Pass quantization explicitly for encoded integer scores.
void unpack(const tensor::View &source, std::span<float> output,
            std::optional<tensor::Quant> quant = {}, std::stop_token stop = {});
} // namespace didpix::predict
