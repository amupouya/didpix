#pragma once

/// @file
/// @brief Resolve declared dimensions with shared symbolic bounds and explicit assumptions.

#include <didpix/model/inspect.hpp>
#include <stop_token>

namespace didpix::apps::inspector {

using PortInfo = model::PortInfo;
using Interface = model::Interface;

/// Intersect constraints across both directions. Reject unused assumption names.
/// Preserve the distinction between an unknown rank and a scalar.
[[nodiscard]] Interface ports(const model::Signature &signature,
                              const model::Symbols &assumptions = {}, std::stop_token stop = {});

} // namespace didpix::apps::inspector
