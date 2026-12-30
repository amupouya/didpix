#pragma once

/// @file
/// @brief Inspect numeric model inputs and decode known affine quantization.

#include <didpix/media/array.hpp>
#include <didpix/tensor/compare.hpp>
#include <didpix/tensor/quant.hpp>

namespace didpix::apps::probe {

enum class Site { input, prediction, unknown };

struct Capture {
    tensor::View values;
    Site site;
};

struct Facts {
    tensor::Shape shape;
    tensor::DType dtype;
    tensor::Stats stats;
};

/// The host identifies the capture point. Shape alone cannot distinguish predictions.
void validate(Capture capture);
[[nodiscard]] Facts inspect(Capture capture, std::stop_token stop = {});
[[nodiscard]] tensor::Tensor load(std::span<const std::byte> npy, Site site,
                                  const media::Limits &limits = {});
/// Produce real-valued evidence using supplied per-tensor or per-axis parameters.
[[nodiscard]] tensor::Tensor decode(Capture codes, tensor::Quant params,
                                    size_t max_bytes = 256u << 20, std::stop_token stop = {});

} // namespace didpix::apps::probe
