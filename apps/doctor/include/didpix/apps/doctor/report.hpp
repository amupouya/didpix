#pragma once

/// @file
/// @brief Versioned diagnostic locations, severity policy and bounded evidence.

#include <didpix/data/sample.hpp>
#include <array>
#include <bitset>

namespace didpix::apps::doctor {

enum class Severity { info, warning, error };
enum class Check {
    files,
    sidecars,
    format,
    labels,
    coverage,
    boxes,
    shapes,
    points,
    observations,
    track,
    copies,
    leaks,
    count
};
enum class Rule {
    missing_media,
    unreadable,
    corrupt,
    unsupported,
    unverified,
    wrong_format,
    dimensions,
    orphan,
    ambiguous,
    missing_label,
    invalid_label,
    unknown_coverage,
    negative_conflict,
    stale_schema,
    unknown_class,
    duplicate_label,
    cardinality,
    nonfinite,
    invalid_shape,
    outside,
    small,
    duplicate_shape,
    missing_pose,
    missing_calibration,
    stale_calibration,
    units,
    duplicate_sweep,
    broken_track,
    exact_copy,
    split_leak,
    split_constraint,
    uncertain_link,
    count
};

/// The host advances the policy version for changed thresholds and check options.
/// Severity overrides are copied into the report and checked again at comparison.
struct Policy {
    data::Version version{};
    std::array<std::optional<Severity>, static_cast<std::size_t>(Rule::count)> overrides{};
    [[nodiscard]] Severity severity(Rule rule) const;
    bool operator==(const Policy &) const = default;
};

/// The sample is absent for a dataset or unpaired resource. Subject identifies
/// a role, document, sensor or resource. Detail identifies a class, row or shape.
struct Location {
    std::optional<data::Ref> sample;
    std::optional<data::Id> subject, detail;
    std::optional<data::Focus> object;
    std::optional<data::Ref> peer;
    auto operator<=>(const Location &) const = default;
};

struct Finding {
    Check check;
    Rule rule;
    Severity severity;
    Location where;
    std::optional<double> measured, expected;
};

/// Accumulate one scoped run. Scope names the host's immutable cohort definition.
/// Output caps bound stored witnesses only. A partial report never certifies success.
class Report {
public:
    explicit Report(data::Version snapshot, Policy policy = {}, data::Limits limits = {},
                    data::Version scope = {});
    void begin(Check check, std::size_t rows);
    void require(data::Ref ref) const;
    void add(Rule rule, Location where, std::optional<double> measured = {},
             std::optional<double> expected = {});

    void incomplete() noexcept { incomplete_ = true; }

    [[nodiscard]] data::Version version() const noexcept { return snapshot_; }

    [[nodiscard]] data::Version scope() const noexcept { return scope_; }

    [[nodiscard]] const Policy &policy() const & { return policy_; }

    [[nodiscard]] auto checks() const { return checks_; }

    [[nodiscard]] const data::Limits &limits() const & { return limits_; }

    const data::Limits &limits() const && = delete;

    [[nodiscard]] std::size_t count(Severity level) const;

    [[nodiscard]] std::size_t total() const noexcept { return total_; }

    [[nodiscard]] bool complete() const noexcept;

    [[nodiscard]] bool clean() const noexcept { return complete() && !total_; }

    [[nodiscard]] std::span<const Finding> findings() const & { return items_; }

    std::span<const Finding> findings() const && = delete;
    /// Indices ordered by descending severity, then sample, location and rule.
    [[nodiscard]] std::vector<std::size_t> grouped() const;

private:
    data::Version snapshot_, scope_;
    Policy policy_;
    data::Limits limits_;
    std::bitset<static_cast<std::size_t>(Check::count)> checks_;
    std::array<std::size_t, 3> counts_{};
    std::size_t total_ = 0;
    Check current_ = Check::count;
    bool incomplete_ = false;
    std::vector<Finding> items_;
};

} // namespace didpix::apps::doctor
