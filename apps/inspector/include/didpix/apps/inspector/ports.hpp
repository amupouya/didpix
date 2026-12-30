#pragma once

/// @file
/// @brief Resolve declared dimensions with shared symbolic bounds and explicit assumptions.

#include <didpix/model/signature.hpp>
#include <map>
#include <stop_token>

namespace didpix::apps::inspector {

struct PortInfo {
    /// Index into the corresponding input or output list of the signature.
    size_t index;
    bool dynamic;
    std::optional<tensor::Shape> shape;
    std::optional<size_t> bytes;
};

struct Interface {
    std::map<std::string, model::Dim> bounds;
    model::Symbols resolved;
    std::vector<PortInfo> inputs, outputs;
};

/// Intersect constraints across both directions. Reject unused assumption names.
/// Preserve the distinction between an unknown rank and a scalar.
[[nodiscard]] Interface ports(const model::Signature &signature,
                              const model::Symbols &assumptions = {}, std::stop_token stop = {});

} // namespace didpix::apps::inspector
