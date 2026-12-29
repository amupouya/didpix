#pragma once

/// @file
/// @brief Bind sparse source identities to a versioned destination vocabulary.

#include <didpix/fmt/ids.hpp>
#include <didpix/fmt/loss.hpp>

namespace didpix::apps::converter {

struct Label {
    ann::ObjectKey object;
    fmt::Assignment category;
};

/// One entry per physical label row, including the original category after a merge.
struct Link {
    ann::ObjectKey object;
    ann::ClassId source;
    std::optional<ann::ClassId> target;
    std::optional<std::uint64_t> index;
    bool operator==(const Link &) const = default;
};

struct Bindings {
    std::vector<Link> rows;
    std::vector<fmt::Finding> findings;
};

class Mapping {
public:
    /// Use the same class identities in both schemas, in explicit wire order.
    Mapping(data::Version revision, std::vector<ann::ClassId> order, data::Limits limits = {});
    /// Resolve schema changes once. Split choices are per object.
    Mapping(data::Version revision, std::vector<ann::ClassId> order, const ann::Schema &from,
            const ann::Schema &to, std::span<const ann::ClassMap> links, data::Limits limits = {});

    [[nodiscard]] data::Version revision() const noexcept { return revision_; }

    [[nodiscard]] const fmt::Classes &classes() const & noexcept { return classes_; }

    const fmt::Classes &classes() const && = delete;

    [[nodiscard]] const ann::Migration *audit() const & noexcept {
        return plan_ ? &plan_->audit() : nullptr;
    }

    const ann::Migration *audit() const && = delete;
    /// Preserve row order, including unresolved rows. Duplicate object keys are ambiguous.
    [[nodiscard]] Bindings bind(data::Ref sample, data::Version document,
                                std::span<const Label> labels, data::Limits limits = {}) const;

private:
    data::Version revision_;
    fmt::Classes classes_;
    std::optional<fmt::ClassPlan> plan_;
};
} // namespace didpix::apps::converter
