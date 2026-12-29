#pragma once
/// @file
/// @brief Synchronous inference with selected raw outputs and explicit storage ownership.
#include <didpix/model/bind.hpp>
#include <didpix/model/session.hpp>
#include <variant>

namespace didpix::model {

struct Product {
    std::string name, role;
    std::variant<tensor::Tensor, tensor::View> data;

    [[nodiscard]] bool owned() const noexcept {
        return std::holds_alternative<tensor::Tensor>(data);
    }

    /// Caller-provided output storage must outlive every borrowed result.
    [[nodiscard]] tensor::View read() const &;
    tensor::View read() const && = delete;
};

struct Result {
    std::vector<Product> outputs;
    std::size_t input_bytes, output_bytes, owned_bytes;
    Phase phase;
    bool cold;
};

/// Validate all ports and budgets before allocating or dispatching. Only
/// successful invocations return a result. Discard caller buffers on failure.
/// The session retains device, artifact, sidecar and configuration evidence.
[[nodiscard]] Result run(Session &session, std::span<const Input> inputs,
                         std::span<const Output> outputs = {}, Limits limits = {},
                         Phase phase = Phase::inference);

} // namespace didpix::model
