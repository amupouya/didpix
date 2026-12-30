#pragma once

/// @file
/// @brief Aggregate offline evidence and summarize unresolved assumptions without executing code.

#include <didpix/apps/inspector/compat.hpp>
#include <didpix/apps/inspector/files.hpp>
#include <didpix/apps/inspector/graph.hpp>
#include <didpix/apps/inspector/memory.hpp>
#include <didpix/apps/inspector/ports.hpp>
#include <didpix/apps/inspector/quant.hpp>

namespace didpix::apps::inspector {

struct Request {
    model::Symbols symbols = {};
    Assumptions storage = {};
    Contract contract = {};
    std::stop_token stop = {};
};

struct Report {
    /// Names, operator details and tensor declarations are indexed in Artifact::info().
    std::string digest;
    size_t bytes;
    Interface interface;
    model::Report measurements;
    Inventory inventory;
    Memory storage;
    std::vector<Quant> coefficients;
    Mapping mapping;
    Spatial spatial;
    size_t limitations;
};

/// No backend creation, filesystem discovery or model execution. Runtime
/// compatibility is an independent Assessment against a supplied profile.
[[nodiscard]] Report inspect(const Artifact &artifact, const Request &request = {},
                             const model::Files &resources = {});
/// Bounded aggregate JSON. Paths, user metadata, weights, coefficients and
/// tensor contents are omitted. Include the model identity only on request.
[[nodiscard]] std::string summary(const Report &report, bool include_digest = false,
                                  size_t max_bytes = 16384);

} // namespace didpix::apps::inspector
