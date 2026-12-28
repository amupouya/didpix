#include <didpix/ann/schema.hpp>
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace didpix::ann {

namespace {

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Schema preparation cancelled");
    }
}

template <class T> void unique_sorted(std::vector<T> &values, const char *reason) {
    std::ranges::sort(values);
    if (std::ranges::adjacent_find(values) != values.end()) {
        throw std::invalid_argument(reason);
    }
}

// Part ownership is an independent DAG. Reuse the empty traversal stack
// as a queue of classes whose owners have already been processed.
void check_parts(std::span<const Class> classes, std::span<std::size_t> owners,
                 std::vector<std::size_t> &queue, const auto &linked, const std::stop_token &stop) {
    const auto n = classes.size();
    for (std::size_t i = 0; i < n; ++i) {
        if (!owners[i]) {
            queue.push_back(i);
        }
    }
    for (std::size_t i = 0; i < queue.size(); ++i) {
        checkpoint(stop);
        for (auto part : classes[queue[i]].required_parts) {
            const auto j = linked(part);
            if (--owners[j] == 0) {
                queue.push_back(j);
            }
        }
    }
    if (queue.size() != n) {
        throw std::invalid_argument("Cyclic part requirements");
    }
}

} // namespace

Skeleton::Skeleton(std::vector<Landmark> points, std::vector<Bone> edges)
    : points_(std::move(points)), edges_(std::move(edges)), order_(points_.size()) {
    std::iota(order_.begin(), order_.end(), std::size_t{0});
    auto id = [&](std::size_t i) { return points_[i].id; };
    std::ranges::sort(order_, {}, id);
    if (std::ranges::adjacent_find(order_, {}, id) != order_.end()) {
        throw std::invalid_argument("Duplicate landmark ID");
    }
    std::vector<std::string_view> names;
    names.reserve(points_.size());
    flip_.reserve(points_.size());
    for (const auto &point : points_) {
        if (point.name.empty()) {
            throw std::invalid_argument("Empty landmark name");
        }
        names.push_back(point.name);
        auto other = index(point.mirror.value_or(point.id));
        if (!other || points_[*other].mirror.value_or(points_[*other].id) != point.id) {
            throw std::invalid_argument("Invalid landmark pairing");
        }
        flip_.push_back(*other);
    }
    unique_sorted(names, "Duplicate landmark name");
    for (auto &[a, b] : edges_) {
        if (a == b || !index(a) || !index(b)) {
            throw std::invalid_argument("Invalid skeleton edge");
        }
        if (b < a) {
            std::swap(a, b);
        }
    }
    unique_sorted(edges_, "Duplicate skeleton edge");
}

std::optional<std::size_t> Skeleton::index(LandmarkId id) const noexcept {
    auto it =
        std::ranges::lower_bound(order_, id, {}, [&](std::size_t i) { return points_[i].id; });
    if (it == order_.end() || points_[*it].id != id) {
        return {};
    }
    return *it;
}

Schema::Schema(SchemaVersion version, std::vector<Class> classes, Cardinality count,
               const std::stop_token &stop)
    : version_(version), count_(count), classes_(std::move(classes)) {
    checkpoint(stop);
    const auto n = classes_.size();
    if (count.min > count.max || count.max > n) {
        throw std::invalid_argument("Invalid class cardinality");
    }
    std::ranges::sort(classes_, {}, &Class::id);
    if (std::ranges::adjacent_find(classes_, {}, &Class::id) != classes_.end()) {
        throw std::invalid_argument("Duplicate class ID");
    }

    // Flat sibling lists avoid one allocation per parent. Index n is the
    // end of a list and is never interpreted as an external class ID.
    std::vector<std::size_t> first(n, n), next(n, n), owners(n);
    std::size_t roots = n;
    names_.reserve(n);
    auto linked = [&](ClassId id) {
        const auto *c = find(id);
        if (!c) {
            throw std::invalid_argument("Unknown class reference");
        }
        return static_cast<std::size_t>(c - classes_.data());
    };
    for (std::size_t i = 0; i < n; ++i) {
        checkpoint(stop);
        auto &c = classes_[i];
        names_.push_back({i, 0});
        for (std::size_t j = 0; j < c.aliases.size(); ++j) {
            names_.push_back({i, j + 1});
        }
        auto &head = c.parent ? first[linked(*c.parent)] : roots;
        next[i] = std::exchange(head, i);
        unique_sorted(c.required_parts, "Duplicate required part");
        for (auto part : c.required_parts) {
            ++owners[linked(part)];
        }
    }
    // Index positions instead of string views so copies own all lookup data.
    auto name = [&](Name key) { return text(key); };
    std::ranges::sort(names_, {}, name);
    if ((!names_.empty() && text(names_.front()).empty()) ||
        std::ranges::adjacent_find(names_, {}, name) != names_.end()) {
        throw std::invalid_argument("Empty or ambiguous class name");
    }

    // Iterative preorder gives each subtree a half-open interval. Any
    // unreachable node belongs to a cycle or descends from one.
    intervals_.resize(n);
    std::vector<std::size_t> stack;
    stack.reserve(n);
    std::size_t visited = 0;
    for (auto root = roots; root != n; root = next[root]) {
        stack.push_back(root);
        intervals_[root].begin = visited++;
        while (!stack.empty()) {
            checkpoint(stop);
            auto i = stack.back();
            auto child = first[i];
            if (child == n) {
                intervals_[i].end = visited;
                stack.pop_back();
            } else {
                first[i] = next[child];
                intervals_[child].begin = visited++;
                stack.push_back(child);
            }
        }
    }
    if (visited != n) {
        throw std::invalid_argument("Cyclic class hierarchy");
    }

    check_parts(classes_, owners, stack, linked, stop);
}

std::string_view Schema::text(Name key) const noexcept {
    const auto &c = classes_[key.owner];
    return key.slot ? c.aliases[key.slot - 1] : c.name;
}

const Class *Schema::find(ClassId id) const & noexcept {
    auto it = std::ranges::lower_bound(classes_, id, {}, &Class::id);
    return it != classes_.end() && it->id == id ? &*it : nullptr;
}

const Class *Schema::resolve(std::string_view name) const & noexcept {
    auto it = std::ranges::lower_bound(names_, name, {}, [&](Name key) { return text(key); });
    return it != names_.end() && text(*it) == name ? &classes_[it->owner] : nullptr;
}

std::size_t Schema::position(ClassId id) const {
    const auto *c = find(id);
    if (!c) {
        throw std::out_of_range("Unknown class ID");
    }
    return static_cast<std::size_t>(c - classes_.data());
}

bool Schema::is_a(ClassId child, ClassId ancestor) const {
    const auto i = intervals_[position(child)].begin;
    const auto parent = intervals_[position(ancestor)];
    return parent.begin <= i && i < parent.end;
}

LabelError Schema::check(std::span<const ClassId> labels) const {
    if (labels.size() < count_.min || labels.size() > count_.max) {
        return LabelError::count;
    }
    for (auto id : labels) {
        if (!find(id)) {
            return LabelError::unknown;
        }
    }
    std::vector<ClassId> sorted;
    if (!std::ranges::is_sorted(labels)) {
        sorted.assign(labels.begin(), labels.end());
        std::ranges::sort(sorted);
        labels = sorted;
    }
    return std::ranges::adjacent_find(labels) == labels.end() ? LabelError::none
                                                              : LabelError::duplicate;
}

} // namespace didpix::ann
