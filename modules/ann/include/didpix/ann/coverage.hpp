#pragma once

/// @file
/// @brief Scoped examination evidence and eligibility for explicit negative labels.

#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>

namespace didpix::ann {

/// Human examination state, independent of how the annotation was stored.
enum class Examination : std::uint8_t { unseen, partial, complete, negative };

/// Distinguish an absent label file from an intentionally empty one.
enum class LabelFile : std::uint8_t { missing, empty, present };

/// Half-open time range in the pinned source time base.
struct Interval {
    std::int64_t begin, end;
};

/// Empty classes covers every class. Time intervals are half-open.
/// Region and observation keys refer to the caller's pinned source.
struct Scope {
    SampleId sample;
    std::vector<ClassId> classes = {};
    std::optional<std::uint64_t> region = {}, observation = {};
    std::optional<Interval> time = {};
};

/// Evidence for one class, region, observation or time scope.
struct Coverage {
    Scope scope;
    Examination state = Examination::unseen;
    LabelFile file = LabelFile::missing;
    bool ignored = false;
};

/// Unknown overlap cannot establish that the examined area is clear.
enum class Intersection : std::uint8_t { none, yes, unknown };

/// The caller classifies each intersecting observation before eligibility checks.
enum class FactKind : std::uint8_t { positive, ignore, crowd, uncertain };

/// Intersection is the caller's measured result for the combined region,
/// observation and time window. Scope filters sample and class independently.
struct Fact {
    SampleId sample;
    ClassId label;
    ObjectId object;
    Intersection overlap;
    FactKind kind = FactKind::positive;
};

/// Reason a scope cannot safely be used as a negative example.
enum class Exclusion : std::uint8_t {
    none,
    unconfirmed,
    incomplete,
    positive,
    ignored,
    crowd,
    uncertain
};

/// A blocking object is included when an individual fact explains the exclusion.
struct Eligibility {
    Exclusion reason;
    std::optional<ObjectId> witness = {};

    [[nodiscard]] bool eligible() const noexcept { return reason == Exclusion::none; }
};

/// Complete examination and a blank file never imply explicit negative
/// intent. Certification requires exhaustive evidence from the same scope.
[[nodiscard]] Eligibility assess(const Coverage &coverage, const Schema &schema,
                                 std::span<const Fact> facts, bool exhaustive,
                                 const std::stop_token &stop = {});

/// Return a negative copy only after validating the scope and exhaustive supporting evidence.
[[nodiscard]] Coverage confirm_negative(const Coverage &coverage, const Schema &schema,
                                        std::span<const Fact> facts, bool exhaustive,
                                        const std::stop_token &stop = {});

} // namespace didpix::ann
