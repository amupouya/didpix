#pragma once

/// @file
/// @brief Immutable typed pipelines and selection of upstream dependencies.

#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <stop_token>
#include <string>
#include <unordered_map>
#include <vector>

namespace didpix::pipe {

using Id = std::uint64_t;

enum class Kind : std::uint8_t { image, tensor, mask, geometry, labels, observation, scalar };

/// An empty constraint accepts any value on input. A producer must explicitly
/// supply every constraint required by a consumer. Axes are ordered, e.g. HWC.
struct Type {
    Kind kind;
    std::string axes = {}, scalar = {}, unit = {};
    std::optional<Id> frame = {};
    bool operator==(const Type &) const = default;
};

struct Port {
    Id id;
    Type type;
    bool required = true;
    bool many = false;
};

struct Operation {
    Id id;
    Id version;
    bool operator==(const Operation &) const = default;
};

struct Bypass {
    Id output;
    Id input;
};

/// Port IDs are local to a node and direction. Multiple writers are legal
/// only on a variadic input and retain their edge declaration order.
struct Node {
    Id id;
    Operation operation;
    std::vector<Port> inputs, outputs;
    bool enabled = true;
    std::vector<Bypass> bypass = {};
};

/// A missing node identifies an external input by its stable ID. Zero is valid.
struct Wire {
    std::optional<Id> node;
    Id port;
    bool operator==(const Wire &) const = default;
};

struct Edge {
    Wire from;
    Id node;
    Id input;
};

struct Source {
    Id id;
    std::string name;
    Type type;
};

struct Output {
    Id id;
    std::string name;
    Wire from;
};

struct Recipe {
    Id revision;
    std::vector<Source> sources;
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    std::vector<Output> outputs;
};

struct GraphLimits {
    std::size_t nodes = 65536;
    std::size_t ports = 262144;
    std::size_t edges = 524288;
    std::size_t bindings = 65536;
    std::size_t text_bytes = 1u << 24;
};

enum class GraphFault { duplicate, missing, incompatible, bypass, invalid, cycle, request };

/// A cycle witness repeats its first node at the end, in producer-to-consumer order.
struct GraphError : std::invalid_argument {
    GraphFault fault;
    std::optional<Id> node, port;
    std::optional<std::size_t> edge;
    std::vector<Id> cycle;

    GraphError(GraphFault fault, const char *reason, std::optional<Id> node = {},
               std::optional<Id> port = {}, std::optional<std::size_t> edge = {});
};

/// An index into Recipe::sources or a node's output list, after bypass resolution.
struct Slot {
    std::optional<std::size_t> node;
    std::size_t port;
    bool operator==(const Slot &) const = default;
};

struct Link {
    Slot from;
    std::size_t input;
};

/// Indices into the recipe. Sources retain declaration order, nodes follow
/// stable topological order and outputs follow the caller's request.
struct Selection {
    std::vector<std::size_t> sources, nodes, outputs;
};

class Graph {
public:
    /// Take ownership and validate every branch, including disabled and unrequested nodes.
    /// Exceeding a count or text budget throws length_error. Cancellation throws system_error.
    explicit Graph(Recipe recipe, GraphLimits limits = {}, std::stop_token stop = {});

    [[nodiscard]] const Recipe &recipe() const & noexcept { return recipe_; }

    const Recipe &recipe() const && = delete;

    /// Resolve a node's inbound edges by declaration index.
    [[nodiscard]] std::span<const Link> inputs(std::size_t node) const & { return links_.at(node); }

    std::span<const Link> inputs(std::size_t) const && = delete;

    /// Resolve a named output by declaration index, including direct identity routes.
    [[nodiscard]] Slot output(std::size_t index) const { return outputs_.at(index); }

    /// Require distinct output IDs and return only their active upstream closure.
    [[nodiscard]] Selection select(std::span<const Id> outputs, std::stop_token stop = {}) const;

private:
    Recipe recipe_;
    std::vector<std::vector<Link>> links_;
    std::vector<Slot> outputs_;
    std::unordered_map<Id, std::size_t> output_ids_;
    std::vector<std::size_t> order_;
};

} // namespace didpix::pipe
