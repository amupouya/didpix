#pragma once

/// @file
/// @brief Check explicit output roles and numeric contracts without inferring model semantics.

#include <didpix/model/compat.hpp>

namespace didpix::apps::inspector {

struct Meaning {
    std::string name, role;
    /// Optional axes and scalar type expected by a consumer.
    std::string axes = {};
    std::optional<tensor::DType> dtype = {};
};

struct Mapping {
    model::Properties roles, axes;
    std::vector<model::Finding> issues;

    [[nodiscard]] bool complete() const noexcept { return issues.empty(); }
};

/// Every output needs a nonblank role. "raw" explicitly requests tensor
/// inspection and does not imply a decoder or a prediction task.
[[nodiscard]] Mapping adapter(const model::Signature &signature, std::span<const Meaning> meanings,
                              std::stop_token stop = {});

} // namespace didpix::apps::inspector
