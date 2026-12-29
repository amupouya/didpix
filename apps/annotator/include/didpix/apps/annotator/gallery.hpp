#pragma once

/// @file
/// @brief Filter object galleries and resume a pinned queue after an edit.

#include <didpix/data/sample.hpp>

namespace didpix::apps::annotator {

struct Focus {
    data::Ref sample;
    data::Focus target;
    auto operator<=>(const Focus &) const = default;
};

/// One occurrence per object, in the host's queue order.
struct Item {
    Focus focus;
    std::span<const ann::ClassId> classes;
    std::optional<double> area = {};
    std::span<const data::Id> issues = {};
};
enum class Order { queue, area, category, issue };

struct Filter {
    std::optional<ann::ClassId> category = {};
    std::optional<data::Id> issue = {};
    std::optional<double> min_area = {}, max_area = {};
    Order order = Order::queue;
};

/// Return source indices. Category and issue groups use the first supplied
/// value as the primary key. Missing values sort last. Ties retain queue order.
[[nodiscard]] std::vector<std::size_t> gallery(std::span<const Item> input, Filter filter = {},
                                               data::Limits limits = {});

struct Bookmark {
    data::Version queue;
    Focus focus;
    std::size_t position;
};
enum class Resume { same, moved, changed, missing };

struct Return {
    Resume state;
    std::optional<std::size_t> position;
};

/// A changed identity or revision requires explicit reconciliation.
[[nodiscard]] Return resume(Bookmark saved, data::Version queue, std::span<const Item> current,
                            data::Limits limits = {});

} // namespace didpix::apps::annotator
