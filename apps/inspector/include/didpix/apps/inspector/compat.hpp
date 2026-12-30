#pragma once

/// @file
/// @brief Assess runtime and adapter requirements without compiling or executing a model.

#include <didpix/apps/inspector/artifact.hpp>
#include <didpix/apps/inspector/adapter.hpp>
#include <didpix/apps/inspector/spatial.hpp>

namespace didpix::apps::inspector {

struct Contract {
    std::span<const Meaning> outputs = {};
    std::span<const Requirement> spatial = {};
    std::span<const model::Port> supplied = {};
};

/// Immutable preflight evidence. Passing checks does not guarantee kernel availability.
class Assessment {
public:
    Assessment(const Artifact &artifact, const model::Profile &runtime, Contract contract = {},
               const model::Files &files = {}, std::stop_token stop = {});
    [[nodiscard]] bool ready() const noexcept;

    [[nodiscard]] const Mapping &mapping() const & noexcept { return mapping_; }

    [[nodiscard]] const Spatial &inputs() const & noexcept { return inputs_; }

    [[nodiscard]] std::span<const model::Finding> issues() const & noexcept { return issues_; }

    [[nodiscard]] const std::string &digest() const & noexcept { return digest_; }

    [[nodiscard]] const model::Properties &resources() const & noexcept { return resources_; }

    [[nodiscard]] const model::Profile &runtime() const & noexcept { return runtime_; }

    const Mapping &mapping() const && = delete;
    const Spatial &inputs() const && = delete;
    std::span<const model::Finding> issues() const && = delete;
    const std::string &digest() const && = delete;
    const model::Properties &resources() const && = delete;
    const model::Profile &runtime() const && = delete;

private:
    std::string digest_;
    model::Profile runtime_;
    Mapping mapping_;
    Spatial inputs_;
    model::Properties resources_;
    std::vector<model::Finding> issues_;
};

} // namespace didpix::apps::inspector
