#pragma once

/// @file
/// @brief Explicitly run one preflighted session and retain bounded samples of raw outputs.

#include <didpix/apps/inspector/compat.hpp>
#include <didpix/model/run.hpp>
#include <didpix/tensor/compare.hpp>

namespace didpix::apps::inspector {

struct TrialLimits {
    model::Limits execution{64u << 20, 64u << 20};
    size_t outputs = 128;
    size_t per_output = 8;
    size_t values = 256;
};

struct Sample {
    std::string name, role;
    tensor::DType dtype;
    tensor::Shape shape;
    tensor::Stats stats;
    /// Logical prefix in row-major order. Full raw values stay with the runtime.
    std::vector<long double> prefix;
    bool truncated;
};

struct Trial {
    model::Identity identity;
    size_t input_bytes, output_bytes;
    std::vector<Sample> samples;
};

/// This is the only Inspector operation that invokes a worker. Supply named
/// inputs and any data-dependent output shapes. Caller-owned destinations
/// remain available for independent parity checks.
[[nodiscard]] Trial trial(const Assessment &assessment, model::Session &session,
                          std::span<const model::Input> inputs,
                          std::span<const model::Output> outputs = {}, TrialLimits limits = {});

} // namespace didpix::apps::inspector
