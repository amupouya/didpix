#pragma once

/// @file
/// @brief Emit fixed-input preprocessing code only for identifiable supported transforms.

#include <didpix/apps/probe/infer.hpp>
#include <string>

namespace didpix::apps::probe {

enum class Backend { opencv, torchvision };
enum class Blocker { none, unknown, ambiguous, signature, sampling, residual };

struct Program {
    Blocker blocker;
    std::string code;
};

/// Input is RGB8, HWC in OpenCV and CHW in torchvision. Output is float32
/// in the observed axes. The host validates emitted code on held-out targets.
[[nodiscard]] Program generate(const Inference &result, Backend backend);

} // namespace didpix::apps::probe
