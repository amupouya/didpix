#pragma once

#include <didpix/data/sample.hpp>
#include <didpix/data/snapshot.hpp>
#include <didpix/data/select.hpp>
#include <array>

namespace didpix::data {

struct Distribution {
    Version snapshot;
    Id samples = 0, objects = 0, occurrences = 0, observations = 0, missing = 0, excluded = 0,
       unknown = 0;
    std::array<Id, 4> examinations{};
    std::array<Id, 3> files{};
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

enum class Status { valid, missing, invalid, excluded };

struct Measure {
    double value;
    Status status = Status::valid;
};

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
    explicit Histogram(Scale scale, Limits = {});
    void add(std::span<const Measure> values, Limits = {});
    void merge(const Histogram &disjoint, Limits = {});
    const Scale &scale() const & { return scale_; }
    const Scale &scale() const && = delete;
    std::span<const Id> bins() const & { return bins_; }
    std::span<const Id> bins() const && = delete;
    Id count(Status category = Status::valid) const;
    Id below() const { return below_; }
    Id above() const { return above_; }
    std::optional<double> mean() const;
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

struct Delta {
    Id before, after;
    long double absolute;
    std::optional<long double> relative;
};

std::vector<Delta> compare(const Histogram &, const Histogram &, Limits = {});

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

Slices slice(const Selection &, const Column &groups, const Column &values, const Scale &,
             std::size_t examples = 0, Limits = {});

} // namespace didpix::data
