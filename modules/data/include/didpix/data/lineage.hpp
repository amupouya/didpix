#pragma once

#include <didpix/data/sample.hpp>

namespace didpix::data {

enum class Origin { original, generated, derived, unavailable, withheld, external };

struct Node {
    Ref ref;
    Origin origin;
    std::optional<Version> operation, recipe, draws, warnings, loss;
    std::optional<Id> seed;
    bool operator==(const Node &) const = default;
};

struct Edge {
    Ref output, input;
    Id role, ordinal;
    std::optional<Version> correspondence;
    bool operator==(const Edge &) const = default;
};

enum class Walk { ancestors, descendants };

struct Trace {
    std::vector<Ref> visited, roots, gaps;
    bool complete = true;
};

/// A sparse graph over immutable revisions. A gap is never an original.
class Lineage {
public:
    Lineage(std::span<const Node>, std::span<const Edge>, Limits = {});
    std::span<const Node> nodes() const & { return nodes_; }
    std::span<const Node> nodes() const && = delete;
    std::span<const Edge> parents(Ref) const &;
    std::span<const Edge> parents(Ref) const && = delete;
    std::span<const Edge> edges() const & { return edges_; }
    std::span<const Edge> edges() const && = delete;
    const Node *find(Ref) const &;
    const Node *find(Ref) const && = delete;
    Trace trace(Ref, Walk direction = Walk::ancestors, Limits = {}) const;
    std::optional<std::vector<Edge>> path(Ref output, Ref ancestor, Limits = {}) const;

    /// Weak components identify related origins without enumerating every ancestor pair.
    /// Each result is aligned to nodes(). Missing ancestry propagates to descendants.
    struct Family {
        Ref leader;
        bool unresolved;
    };
    std::vector<Family> families(Limits = {}) const;

private:
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;
    std::vector<std::size_t> offsets_, reverse_, children_, targets_, sources_, order_;
    std::size_t index(Ref) const;
};

} // namespace didpix::data
