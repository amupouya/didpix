#pragma once

/// @file
/// @brief Own one bounded ONNX snapshot and its parsed main graph.

#include <didpix/model/meta.hpp>
#include <didpix/model/graph.hpp>

namespace didpix::apps::inspector {

/// Parsing borrows no external files and never initializes an execution backend.
class Artifact {
public:
    explicit Artifact(io::Reader input, model::GraphLimits limits = {});

    [[nodiscard]] const model::Artifact &snapshot() const & noexcept { return snapshot_; }

    const model::Artifact &snapshot() const && = delete;

    [[nodiscard]] const model::Graph &graph() const & noexcept { return graph_; }

    const model::Graph &graph() const && = delete;

    [[nodiscard]] const model::Description &info() const & noexcept { return graph_.info(); }

    const model::Description &info() const && = delete;

    [[nodiscard]] const std::string &digest() const & noexcept { return snapshot_.digest(); }

    const std::string &digest() const && = delete;

    [[nodiscard]] size_t bytes() const noexcept { return snapshot_.bytes().size(); }

private:
    model::Artifact snapshot_;
    model::Graph graph_;
};

} // namespace didpix::apps::inspector
