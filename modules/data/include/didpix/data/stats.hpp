#pragma once

/// @file
/// @brief Revision-aware counts, mergeable histograms and grouped numeric summaries.

#include <didpix/data/sample.hpp>
#include <didpix/data/snapshot.hpp>
#include <didpix/data/select.hpp>
#include <array>

namespace didpix::data {

/// Counts use distinct denominators for samples, document objects, labels and sensor views.
struct Distribution {
    Version snapshot;
    Id samples = 0, objects = 0, occurrences = 0, observations = 0, missing = 0, excluded = 0,
       unknown = 0;
    std::array<Id, 4> examinations{};
    std::array<Id, 3> files{};

    /// One multi-label object can contribute to several class rows.
    struct Class {
        Id label, samples, objects, occurrences;
    };

    std::vector<Class> classes;
    decltype(Slot::time) first, last;
    std::optional<Id> timebase;
    bool incomparable = false;
};

/// Counts scoped coverage records separately from unique document objects.
Distribution summarize(const Snapshot &, const Selection &,
                       decltype(Document::layer) layer = decltype(Document::layer)::annotation,
                       Limits = {});

/// Distinguish missing measurements from invalid values and deliberate exclusions.
enum class Status { valid, missing, invalid, excluded };

/// Only valid finite values contribute to numeric moments.
struct Measure {
    double value;
    Status status = Status::valid;
};

/// A binning contract includes field revision, physical unit and optional label schema.
struct Scale {
    Version field;
    Id unit;
    std::vector<double> edges;
    std::optional<Version> schema;
    bool operator==(const Scale &) const = default;
};

/// Bins are half-open except for the inclusive final upper edge.
class Histogram {
public:
    /// Require at least two finite edges in strictly increasing order.
    explicit Histogram(Scale scale, Limits = {});

    /// Accumulate one batch. Nonfinite numeric inputs count as invalid measurements.
    void add(std::span<const Measure> values, Limits = {});

    /// Combine disjoint inputs using their actual counts. Scales must match exactly.
    void merge(const Histogram &disjoint, Limits = {});

    const Scale &scale() const & { return scale_; }

    const Scale &scale() const && = delete;

    /// Valid values outside the declared range are counted separately.
    std::span<const Id> bins() const & { return bins_; }

    std::span<const Id> bins() const && = delete;
    Id count(Status category = Status::valid) const;

    Id below() const { return below_; }

    Id above() const { return above_; }

    /// No mean is defined when the valid count is zero.
    std::optional<double> mean() const;

    /// Sample variance needs two valid values. Population variance needs one.
    std::optional<double> variance(bool sample = false) const;

    std::optional<double> min() const { return low_; }

    std::optional<double> max() const { return high_; }

private:
    Scale scale_;
    std::vector<Id> bins_;
    std::array<Id, 4> counts_{};
    Id below_ = 0, above_ = 0;
    std::optional<double> low_, high_;
    long double mean_ = 0, m2_ = 0;
};

/// Signed count difference. Relative change is undefined for a zero baseline.
struct Delta {
    Id before, after;
    long double absolute;
    std::optional<long double> relative;
};

/// Compare corresponding bins only when the two scale contracts agree.
std::vector<Delta> compare(const Histogram &, const Histogram &, Limits = {});

/// One group distribution with a bounded set of representative subject references.
struct Slice {
    Id group;
    Histogram values;
    std::vector<Subject> examples;
};

/// Both columns are pinned to the selection. Absent group keys form the unknown slice.
struct Slices {
    std::vector<Slice> groups;
    std::size_t unknown = 0;
};

/// Group pinned numeric evidence by integer key and count subjects without a group.
Slices slice(const Selection &, const Column &groups, const Column &values, const Scale &,
             std::size_t examples = 0, Limits = {});

} // namespace didpix::data
