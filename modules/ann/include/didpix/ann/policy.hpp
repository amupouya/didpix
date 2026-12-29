#pragma once

/// @file
/// @brief Versioned decisions over measured label evidence.

#include <didpix/ann/schema.hpp>

namespace didpix::ann {

/// The caller decides how to apply the recommended action to the document.
enum class Action : std::uint8_t { keep, drop, ignore, review };

/// Identify the condition that determined the result, including missing evidence.
enum class Reason : std::uint8_t { passed, missing, visibility, size, part, cooccurrence, overlap };

/// Minimums and maximums are inclusive. Size is in caller-declared
/// units, identical for the rule and supplied measurements.
struct Rule {
    ClassId label;
    Action failure = Action::review;
    std::optional<double> min_visibility = {}, min_size = {}, max_overlap = {};
    bool require_parts = false;
    std::vector<ClassId> companions = {};
};

/// Supply measurements in the units of the rule. Absence means unobserved.
struct Measurement {
    std::uint64_t object;
    ClassId label;
    std::optional<double> visibility = {}, size = {}, overlap = {};

    /// Supply sorted IDs. Missing evidence differs from an observed empty set.
    std::optional<std::span<const ClassId>> parts = {}, neighbors = {};
};

/// Preserve the object and class behind an outcome for later inspection.
struct Decision {
    std::uint64_t object;
    ClassId label;
    Action action;
    Reason reason;
    std::optional<ClassId> related = {};
};

/// Prepare only the class rules supplied by the caller. Evaluation is
/// read-only. Missing rules or required measurements produce review.
class Policy {
public:
    /// Resolve class and part requirements against the specified schema revision.
    Policy(std::uint64_t version, const Schema &schema, std::vector<Rule> rules);

    [[nodiscard]] std::uint64_t version() const noexcept { return version_; }

    [[nodiscard]] SchemaVersion schema() const noexcept { return schema_; }

    /// Evaluate one object without mutating its labels or evidence.
    [[nodiscard]] Decision decide(const Measurement &m) const;

    /// Require a matching schema version and produce decisions in measurement order.
    [[nodiscard]] std::vector<Decision> evaluate(SchemaVersion version,
                                                 std::span<const Measurement> input,
                                                 std::size_t max_rows,
                                                 const std::stop_token &stop = {}) const;

private:
    struct Prepared {
        Rule rule;
        std::vector<ClassId> parts;
    };

    std::uint64_t version_;
    SchemaVersion schema_;
    std::vector<Prepared> rules_;
};

/// Map explicit landmark IDs without assuming row order or modifying coordinates.
[[nodiscard]] std::vector<LandmarkId> mirror(const Skeleton &skeleton,
                                             std::span<const LandmarkId> ids);

} // namespace didpix::ann
