#pragma once

/// @file
/// @brief Emit a shape-checked Python/OpenCV transform or explain every unsupported stage.

#include <didpix/apps/playground/plan.hpp>
#include <string>

namespace didpix::apps::playground {

struct Blocker {
    data::Id stage;
    std::string reason;
};

struct Code {
    std::string python;
    std::vector<Blocker> unsupported;
};

/// The input must use the planned channel order. Grayscale arrays are HW.
/// A failed export never provides a partial program that silently skips work.
[[nodiscard]] Code export_code(const Plan &plan, size_t max_bytes = 16u << 20);

} // namespace didpix::apps::playground
