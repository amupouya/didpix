#pragma once

/// @file
/// @brief Trace graph outputs and intermediates to contributing operators, weights and inputs.

#include <didpix/model/graph.hpp>
#include <string_view>

namespace didpix::apps::inspector {

struct Route {
    /// Indices in main-graph order. Model limitations can hide nested dependencies.
    std::vector<size_t> nodes, inputs, weights;
    bool incomplete = false;
};

/// Follow one named tensor upstream without expanding unrelated branches.
[[nodiscard]] Route route(const model::Graph &graph, std::string_view value,
                          std::stop_token stop = {});

} // namespace didpix::apps::inspector
