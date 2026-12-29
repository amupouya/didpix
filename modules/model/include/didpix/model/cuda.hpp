#pragma once

/// @file
/// @brief Synchronous inference between named, caller-owned CUDA buffers.

#include <didpix/model/bind.hpp>
#include <didpix/model/session.hpp>
#include <didpix/tensor/cuda.hpp>

namespace didpix::model {

struct Resident {
    std::string name;
    tensor::CudaBuffer value;
};

/// Bind all inputs and at least one explicit output on the worker's GPU.
/// Each output needs its exact shape, including data-dependent dimensions.
/// The caller may reuse the buffers on return. Discard outputs on failure.
/// Return true for the worker's first invocation, including warmup.
[[nodiscard]] bool run_device(Session &session, std::span<const Resident> inputs,
                              std::span<const Resident> outputs, Limits limits = {},
                              Phase phase = Phase::inference);
} // namespace didpix::model
