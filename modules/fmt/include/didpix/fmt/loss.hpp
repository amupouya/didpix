#pragma once

/// @file
/// @brief Field-level compatibility, export preflight and independent re-read comparisons.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/ids.hpp>
#include <didpix/data/sample.hpp>
#include <didpix/ann/object.hpp>
#include <set>
#include <tuple>

namespace didpix::fmt {

/// Resolve external keys before comparing. Local indices and file names
/// cannot identify an object across formats.
struct Subject {
    data::Ref sample;
    data::Version document;
    std::optional<ann::ObjectKey> object = {};
    Entity kind = Entity::sample;
    std::optional<std::uint64_t> element = {};
    auto operator<=>(const Subject &) const = default;
};

struct FieldKey {
    Subject subject;
    std::string path;
    auto operator<=>(const FieldKey &) const = default;
};

/// An explicitly empty string differs from null, unknown and absent data.
enum class Presence { absent, unknown, null };
using Value = std::variant<Presence, bool, std::int64_t, std::uint64_t, double, std::string>;

enum class Change : std::uint8_t {
    exact,
    reversible,
    quantized,
    approximated,
    omitted,
    unsupported,
    unresolved,
    invalid
};
enum class Severity { info, decision, blocker };

/// The adapter reports the native file's behavior even when an external
/// sidecar can recover the field. Recovery requires an independently checked join.
struct Finding {
    FieldKey field;
    Change change;
    std::string reason;
    Value before = Presence::unknown, after = Presence::unknown;
    std::string units = {};
    std::optional<data::Version> recovery = {};

    /// Derive the severity from the recorded conversion outcome.
    [[nodiscard]] Severity severity() const noexcept;
    bool operator==(const Finding &) const = default;
};

struct Totals {
    std::size_t fields = 0, samples = 0, objects = 0, blockers = 0, decisions = 0, recovered = 0;
    std::array<std::size_t, 8> by_change{};
};

struct Report {
    ProfileKey target;
    Totals totals;
    std::vector<Finding> examples;

    /// False means the reported counts describe only a prefix.
    bool complete;
};

/// Aggregate batches exactly. Examples and distinct-identity storage have
/// separate ceilings. Discard the accumulator after an exception.
class Audit {
public:
    explicit Audit(ProfileKey target, std::size_t examples = 32, data::Limits limits = {});

    /// Accumulate a bounded batch of findings under the audit's reporting limits.
    void add(std::span<const Finding> batch);

    /// Finalize the totals and retain whether the caller examined all inputs.
    [[nodiscard]] Report finish(bool complete) &&;

private:
    Report report_;
    std::size_t cap_, used_ = 0;
    data::Limits limits_;
    std::set<data::Ref> samples_;
    std::set<std::tuple<data::Ref, data::Version, ann::ObjectKey>> objects_;
};

/// Pin the caller's immutable source, selection, mapping, resource manifest
/// and target-ready data. Version zero is valid in every position.
struct ExportKey {
    ProfileKey target;
    data::Version source, selection, mapping, resources, prepared;
    std::string settings;
    std::vector<data::Version> sidecars = {};
    bool operator==(const ExportKey &) const = default;
};

/// An approval references the exact field and both values in the prepared
/// findings. Unsupported, unresolved and invalid values cannot be approved.
class Plan {
public:
    [[nodiscard]] const Report &report() const & noexcept { return report_; }

    const Report &report() const && = delete;

    [[nodiscard]] bool ready() const noexcept { return ready_; }

    /// Call immediately before opening a destination or invoking a byte sink.
    void require(const ExportKey &current) const;

private:
    friend Plan check(ExportKey, std::span<const Finding>, std::span<const Finding>, bool,
                      std::size_t, data::Limits);
    Plan(ExportKey key, Report report, bool ready);
    ExportKey key_;
    Report report_;
    bool ready_;
};

/// A complete scan and one explicit decision per irreversible field are
/// required. The prepared facts must already contain the chosen substitutes.
[[nodiscard]] Plan check(ExportKey key, std::span<const Finding> findings,
                         std::span<const Finding> decisions = {}, bool complete = true,
                         std::size_t examples = 32, data::Limits limits = {});

struct Fact {
    FieldKey field;
    Value value;

    /// Only explicitly continuous binary64 values allow absolute tolerance.
    std::string units = {};
    bool continuous = false;
};

struct Comparison {
    std::size_t matched = 0, missing = 0, extra = 0, changed = 0, incomparable = 0, within = 0;

    /// Max absolute drift by unit. Each index refers to the source fact.
    struct Drift {
        std::string units;
        double maximum;
        std::size_t index;
    };

    std::vector<Drift> drift;
    std::vector<FieldKey> examples;
};

struct Tolerance {
    std::string_view units;
    double absolute;
};

/// Inputs carry resolved identities and values in original units. Compare
/// unordered facts by exact key. Duplicate keys are ambiguous and rejected.
[[nodiscard]] Comparison compare(std::span<const Fact> before, std::span<const Fact> after,
                                 std::span<const Tolerance> tolerances = {},
                                 std::size_t examples = 32, data::Limits limits = {});

} // namespace didpix::fmt
