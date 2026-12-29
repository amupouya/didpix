#include <didpix/data/lineage.hpp>
#include <algorithm>
#include <numeric>

namespace didpix::data {

namespace {

bool gap(Origin o) {
    return o == Origin::unavailable || o == Origin::withheld || o == Origin::external;
}

} // namespace

const Node *Lineage::find(Ref ref) const & {
    auto it = std::ranges::lower_bound(nodes_, ref, {}, &Node::ref);
    return it == nodes_.end() || it->ref != ref ? nullptr : &*it;
}

std::size_t Lineage::index(Ref ref) const {
    auto p = find(ref);
    if (!p) {
        throw std::invalid_argument("Unregistered lineage endpoint");
    }
    return p - nodes_.data();
}

std::span<const Edge> Lineage::parents(Ref r) const & {
    auto i = index(r);
    return std::span<const Edge>(edges_).subspan(offsets_[i], offsets_[i + 1] - offsets_[i]);
}

Lineage::Lineage(std::span<const Node> nodes, std::span<const Edge> edges, Limits l) {
    auto n = nodes.size();
    l.check(n);
    l.check(edges.size());
    std::size_t bytes = 0;
    l.charge(bytes, n, sizeof(Node) + 5 * sizeof(std::size_t));
    l.charge(bytes, 2, sizeof(std::size_t));
    l.charge(bytes, edges.size(), sizeof(Edge) + 3 * sizeof(std::size_t));
    nodes_.assign(nodes.begin(), nodes.end());
    std::ranges::sort(nodes_, {}, &Node::ref);
    if (std::ranges::adjacent_find(nodes_, {}, &Node::ref) != nodes_.end()) {
        throw std::invalid_argument("Duplicate revision");
    }
    edges_.assign(edges.begin(), edges.end());

    // Parent order is part of the derivation. Two inputs cannot occupy the same slot of one
    // output.
    auto slot = [](auto &e) { return std::pair(e.output, e.ordinal); };
    std::ranges::sort(edges_, {}, slot);
    if (std::ranges::adjacent_find(edges_, {}, slot) != edges_.end()) {
        throw std::invalid_argument("Duplicate parent slot");
    }
    offsets_.resize(n + 1);
    reverse_.resize(n + 1);
    sources_.reserve(edges.size());
    targets_.reserve(edges.size());
    for (auto &e : edges_) {
        l.check();
        auto a = index(e.output), b = index(e.input);
        if (a == b ||
            (e.input.key.dataset != e.output.key.dataset && nodes_[b].origin != Origin::external)) {
            throw std::invalid_argument("Invalid lineage edge");
        }
        ++offsets_[a + 1];
        ++reverse_[b + 1];
        sources_.push_back(a);
        targets_.push_back(b);
    }
    std::vector<std::size_t> degree(n);
    order_.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        auto &node = nodes_[i];
        auto kind = node.origin;
        degree[i] = offsets_[i + 1];
        if (kind > Origin::external || bool(degree[i]) != (kind == Origin::derived) ||
            ((kind == Origin::generated || kind == Origin::derived) && !node.operation)) {
            throw std::invalid_argument("Inconsistent lineage source");
        }
        if (!degree[i]) {
            order_.push_back(i);
        }
    }
    std::partial_sum(offsets_.begin(), offsets_.end(), offsets_.begin());
    std::partial_sum(reverse_.begin(), reverse_.end(), reverse_.begin());
    children_.resize(edges.size());
    auto cursor = reverse_;
    for (std::size_t i = 0; i < edges.size(); ++i) {
        children_[cursor[targets_[i]]++] = sources_[i];
    }
    for (std::size_t j = 0; j < order_.size(); ++j) {
        l.check();
        auto k = order_[j];
        for (auto i = reverse_[k]; i < reverse_[k + 1]; ++i) {
            if (!--degree[children_[i]]) {
                order_.push_back(children_[i]);
            }
        }
    }
    if (order_.size() != n) {
        throw std::invalid_argument("Cyclic derivation");
    }
}

Trace Lineage::trace(Ref ref, Walk direction, Limits l) const {
    l.check();
    if (direction > Walk::descendants) {
        throw std::invalid_argument("Invalid direction");
    }
    std::size_t bytes = 0;
    l.charge(bytes, nodes_.size(), 1 + sizeof(std::size_t));
    auto start = index(ref);
    Trace result;
    std::vector<bool> seen(nodes_.size());
    seen[start] = true;
    std::vector<std::size_t> q{start};
    auto &offsets = direction == Walk::ancestors ? offsets_ : reverse_;
    auto &targets = direction == Walk::ancestors ? targets_ : children_;
    for (std::size_t j = 0; j < q.size(); ++j) {
        l.check();
        if (j == l.rows || j == l.output) {
            result.complete = false;
            break;
        }
        auto k = q[j];
        auto &n = nodes_[k];
        l.charge(bytes, 1, sizeof(Ref));
        result.visited.push_back(n.ref);
        if (gap(n.origin)) {
            l.charge(bytes, 1, sizeof(Ref));
            result.gaps.push_back(n.ref);
            result.complete = false;
        } else if (n.origin == Origin::original || n.origin == Origin::generated) {
            l.charge(bytes, 1, sizeof(Ref));
            result.roots.push_back(n.ref);
        }
        for (auto i = offsets[k]; i < offsets[k + 1]; ++i) {
            if (!seen[targets[i]]) {
                seen[targets[i]] = true;
                q.push_back(targets[i]);
            }
        }
    }
    return result;
}

std::optional<std::vector<Edge>> Lineage::path(Ref from, Ref to, Limits l) const {
    l.check();
    auto a = index(from), b = index(to);
    std::size_t bytes = 0;
    l.charge(bytes, nodes_.size(), sizeof(std::size_t) * 2);
    std::vector<std::size_t> q{a}, prev(nodes_.size(), edges_.size());
    for (std::size_t j = 0; j < q.size(); ++j) {
        l.check(j + 1);
        auto k = q[j];
        if (k == b) {
            std::vector<Edge> result;
            while (k != a) {
                l.emit(result.size() + 1);
                l.charge(bytes, 1, sizeof(Edge));
                result.push_back(edges_[prev[k]]);
                k = sources_[prev[k]];
            }
            std::ranges::reverse(result);
            return result;
        }
        for (auto i = offsets_[k]; i < offsets_[k + 1]; ++i) {
            auto next = targets_[i];
            if (prev[next] == edges_.size()) {
                prev[next] = i;
                q.push_back(next);
            }
        }
    }
    return {};
}

std::vector<Lineage::Family> Lineage::families(Limits l) const {
    l.check(nodes_.size());
    l.emit(nodes_.size());
    std::size_t bytes = 0;
    l.charge(bytes, nodes_.size(), sizeof(Family) + 1 + sizeof(std::size_t));
    std::vector<Family> out(nodes_.size());
    std::vector<bool> seen(nodes_.size());
    std::vector<std::size_t> q;
    for (auto i : order_) {
        l.check();
        out[i].unresolved = gap(nodes_[i].origin);
        for (auto j = offsets_[i]; j < offsets_[i + 1]; ++j) {
            out[i].unresolved |= out[targets_[j]].unresolved;
        }
    }
    for (std::size_t i = 0; i < nodes_.size(); ++i) {
        if (!seen[i]) {
            q.clear();
            q.push_back(i);
            seen[i] = true;
            auto visit = [&](auto v) {
                if (!seen[v]) {
                    seen[v] = true;
                    q.push_back(v);
                }
            };
            for (std::size_t k = 0; k < q.size(); ++k) {
                l.check();
                auto v = q[k];
                out[v].leader = nodes_[i].ref;
                for (auto j = offsets_[v]; j < offsets_[v + 1]; ++j) {
                    visit(targets_[j]);
                }
                for (auto j = reverse_[v]; j < reverse_[v + 1]; ++j) {
                    visit(children_[j]);
                }
            }
        }
    }
    return out;
}

} // namespace didpix::data
