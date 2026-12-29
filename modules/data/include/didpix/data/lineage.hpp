#pragma once

/// @file
/// @brief Versioned derivation graphs with explicit provenance boundaries.

#include <didpix/data/sample.hpp>

namespace didpix::data {

/// Withheld, unavailable and external inputs are gaps even when they have no parents.
enum class Origin { original, generated, derived, unavailable, withheld, external };

/// One immutable result and the operation, recipe and evidence that produced it.
struct Node {
    Ref ref;
    Origin origin;
    std::optional<Version> operation, recipe, draws, warnings, loss;
    std::optional<Id> seed;
    bool operator==(const Node &) const = default;
};

/// Directed link from output to input. Ordinals preserve repeated inputs in different roles.
struct Edge {
    Ref output, input;
    Id role, ordinal;
    std::optional<Version> correspondence;
    bool operator==(const Edge &) const = default;
};

/// Follow dependencies towards inputs or affected outputs.
enum class Walk { ancestors, descendants };

/// A bounded traversal. Inspect complete before treating the returned roots as exhaustive.
struct Trace {
    std::vector<Ref> visited, roots, gaps;
    bool complete = true;
};

/// A sparse graph over immutable revisions. A gap is never an original.
class Lineage {
public:
    /// Validate endpoints, ordinal uniqueness and acyclicity before publishing either index.
    Lineage(std::span<const Node>, std::span<const Edge>, Limits = {});

    std::span<const Node> nodes() const & { return nodes_; }

    std::span<const Node> nodes() const && = delete;

    /// Return direct inputs in operation order, including repeated uses of one source.
    std::span<const Edge> parents(Ref) const &;
    std::span<const Edge> parents(Ref) const && = delete;

    std::span<const Edge> edges() const & { return edges_; }

    std::span<const Edge> edges() const && = delete;

    /// Locate an exact revision without falling back to a newer version.
    const Node *find(Ref) const &;
    const Node *find(Ref) const && = delete;

    /// Visit each reachable revision once and report explicit or budget-induced gaps.
    Trace trace(Ref, Walk direction = Walk::ancestors, Limits = {}) const;

    /// Find a shortest recorded route to an ancestor. Missing evidence cannot prove independence.
    std::optional<std::vector<Edge>> path(Ref output, Ref ancestor, Limits = {}) const;

    /// Weak components identify related origins without enumerating every ancestor pair.
    /// Each result is aligned to nodes(). Missing ancestry propagates to descendants.
    struct Family {
        Ref leader;
        bool unresolved;
    };

    /// Compute weak components and propagate unresolved ancestry in topological order.
    std::vector<Family> families(Limits = {}) const;

private:
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;
    std::vector<std::size_t> offsets_, reverse_, children_, targets_, sources_, order_;
    std::size_t index(Ref) const;
};

} // namespace didpix::data
