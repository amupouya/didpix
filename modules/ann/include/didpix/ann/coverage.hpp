#pragma once

#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>

namespace didpix::ann {

enum class Examination : std::uint8_t { unseen, partial, complete, negative };

enum class LabelFile : std::uint8_t { missing, empty, present };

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

struct Coverage {
    Scope scope;
    Examination state = Examination::unseen;
    LabelFile file = LabelFile::missing;
    bool ignored = false;
};

enum class Intersection : std::uint8_t { none, yes, unknown };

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

enum class Exclusion : std::uint8_t {
    none,
    unconfirmed,
    incomplete,
    positive,
    ignored,
    crowd,
    uncertain
};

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
[[nodiscard]] Coverage confirm_negative(const Coverage &coverage, const Schema &schema,
                                        std::span<const Fact> facts, bool exhaustive,
                                        const std::stop_token &stop = {});

} // namespace didpix::ann
