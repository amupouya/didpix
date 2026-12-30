#pragma once

/// @file
/// @brief Deliver only selected, revision-checked suggestions without changing labels.

#include <didpix/apps/inference/evidence.hpp>
#include <didpix/predict/proposal.hpp>

namespace didpix::apps::inference {

struct Payload {
    size_t index;
    uint64_t proposal, payload;
};

/// Supply stable IDs in selection order. Exact geometry and frame identity
/// distinguish repeated rejections from new evidence, even across reruns.
[[nodiscard]] predict::Suggestions handoff(const Evidence &evidence, size_t frame,
                                           const Pin &current, std::span<const Payload> ids,
                                           const ann::Rejections &rejected,
                                           size_t max_bytes = 1u << 26, std::stop_token stop = {});

} // namespace didpix::apps::inference
