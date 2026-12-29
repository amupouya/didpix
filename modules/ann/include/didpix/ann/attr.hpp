#pragma once

/// @file
/// @brief Typed annotation attributes and bounded validation of caller-owned rows.

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stop_token>
#include <string>
#include <variant>
#include <vector>

namespace didpix::ann {

/// Field identity is independent of its position in the schema.
using FieldId = std::uint64_t;

/// Preserve integer signedness and precision when inspecting imported values.
using Value = std::variant<bool, std::int64_t, std::uint64_t, double, std::string>;

/// Choice fields restrict values to an explicit vocabulary.
enum class FieldType : std::uint8_t { boolean, i64, u64, real, text, choice };

/// Required controls presence. Inclusive counts apply only when present.
/// Bounds are numeric and inclusive. Allowed values use the exact field
/// type. A choice is a nonempty vocabulary of distinct nonempty strings.
/// Selecting the same choice twice in one assignment is invalid.
struct Field {
    FieldId id;
    std::string name;
    FieldType type;
    bool required = false;
    std::size_t min_count = 1, max_count = 1;
    std::optional<Value> low = {}, high = {};
    std::vector<Value> allowed = {};
};

/// Sparse input, borrowed only during validation. An empty value list,
/// an empty string and an absent assignment have different meanings.
struct Assignment {
    FieldId field;
    std::span<const Value> values;
};

/// Borrow a sequence of assignments for one subject.
using AttrRow = std::span<const Assignment>;

/// Per-field validation failures reported at their input positions.
enum class AttrError : std::uint8_t {
    missing,
    duplicate,
    unknown,
    count,
    type,
    nonfinite,
    range,
    disallowed,
    repeated_choice
};

struct AttrIssue {
    std::size_t row;
    FieldId field;
    AttrError reason;
    bool operator==(const AttrIssue &) const = default;
};

/// An incomplete report cannot certify validity, even when it contains no issues.
struct AttrReport {
    std::vector<AttrIssue> issues;
    bool complete = true;

    [[nodiscard]] bool valid() const noexcept { return complete && issues.empty(); }
};

/// Total input limits for the batch, including unknown and repeated fields.
/// Text bytes exclude terminators. Only the diagnostic limit permits truncation.
struct AttrBudget {
    std::size_t rows, assignments, values, text_bytes, issues;
};

/// Own a prepared, immutable vocabulary. Field IDs and names must be
/// unique. Invalid definitions throw invalid_argument. Lookup and iteration
/// borrow from this object. Field IDs and allowed values are sorted.
class Attributes {
public:
    /// Own and validate field definitions before checking any rows.
    explicit Attributes(std::vector<Field> fields);

    [[nodiscard]] std::span<const Field> fields() const & noexcept { return fields_; }

    std::span<const Field> fields() const && = delete;

    /// Return a borrowed definition or null for an unknown field ID.
    [[nodiscard]] const Field *find(FieldId id) const & noexcept;
    const Field *find(FieldId) const && = delete;

    /// Return the first error per field in (row, field ID) order.
    /// Duplicate keys take precedence over unknown keys and invalid values.
    /// Stop at the first unreportable issue with complete=false.
    /// Throw length_error on input budget exhaustion or runtime_error on cancellation.
    [[nodiscard]] AttrReport validate(std::span<const AttrRow> rows, AttrBudget budget,
                                      const std::stop_token &stop = {}) const;

private:
    std::vector<Field> fields_;
    std::vector<FieldId> required_;
};

} // namespace didpix::ann
