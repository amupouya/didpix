#pragma once
/// @file
/// @brief Offline preflight of a model against an explicit execution profile.
#include <didpix/model/graph.hpp>
#include <set>

namespace didpix::model {

/// A profile is a preflight ceiling. Backend compilation verifies kernels
/// and type combinations that cannot be established from metadata alone.
struct Profile {
    std::string engine, version, device;
    std::int64_t max_ir;
    std::map<std::string, std::int64_t> opsets;
    std::set<tensor::DType> types;
    bool dynamic = true, external = true;
    std::set<std::pair<std::string, std::string>> operators = {};
};

enum class Issue {
    structure,
    version,
    domain,
    operation,
    type,
    rank,
    dynamic,
    external,
    meaning,
    missing,
    axes,
    unit,
    fields,
    sensors,
    frame
};

struct Finding {
    Issue issue;
    std::string subject;
};

/// Compare source conventions before preprocessing. Empty requirements impose
/// no convention. A missing calibration tensor is reported by name. Numeric
/// shapes and byte layouts are validated separately at binding time.
[[nodiscard]] std::vector<Finding> conventions(const Signature &required,
                                               std::span<const Port> supplied);

/// Give every output a caller-defined role, including an explicit "raw"
/// for tensor-only analysis. This layer never assigns detection semantics.
[[nodiscard]] std::vector<Finding> compatibility(const Graph &graph, const Profile &profile,
                                                 const Properties &roles, const Files &files = {},
                                                 std::stop_token stop = {});
} // namespace didpix::model
