#include <didpix/data/stats.hpp>
#include <algorithm>
#include <cmath>
#include <tuple>

namespace didpix::data {

namespace {

void require(bool ok) {
    if (!ok) {
        throw std::invalid_argument("Incompatible statistics input");
    }
}

void add_count(Id &value, Id increment) {
    if (increment > UINT64_MAX - value) {
        throw std::overflow_error("Statistics count");
    }
    value += increment;
}

using Occurrence = std::tuple<Id, Focus, Key>;

void check_subjects(const Sample &sample, std::span<const Subject> group, Level level,
                    std::vector<bool> &found) {
    if (level == Level::observation) {
        for (auto &focus : group) {
            require(sample.role(*focus.role) != nullptr);
        }
    }
    if (level == Level::object) {
        found.assign(group.size(), false);
        for (auto &label : sample.labels) {
            Subject item{sample.ref, label.focus};
            auto pos = std::ranges::lower_bound(group, item);
            if (pos != group.end() && *pos == item) {
                found[pos - group.begin()] = true;
            }
        }
        require(std::ranges::all_of(found, [](bool x) { return x; }));
    }
}

void count_sample(const Sample &sample, std::span<const Subject> group, Level level,
                  decltype(Document::layer) layer, Distribution &out) {
    ++out.samples;
    if (!sample.labels_complete) {
        ++out.unknown;
    }
    for (auto &s : sample.slots) {
        if (level == Level::observation &&
            !std::ranges::binary_search(group, Subject{sample.ref, {}, s.role})) {
            continue;
        }
        ++out.observations;
        if (s.state != Availability::available) {
            ++out.missing;
        }
        if (s.time) {
            if (out.timebase && s.timebase != out.timebase) {
                out.incomparable = true;
            }
            out.timebase = s.timebase;
            out.first = std::min(out.first.value_or(*s.time), *s.time);
            out.last = std::max(out.last.value_or(*s.time), *s.time);
        }
    }
    for (auto &a : sample.coverage) {
        if (sample.document(a.document)->layer == layer) {
            ++out.examinations[static_cast<std::size_t>(a.state)];
            ++out.files[static_cast<std::size_t>(a.file)];
        }
    }
}

// A multilabel object can contribute several occurrences but only one object
// per class. Sort on (class, focus, sample) to count those distinct populations.
void count_classes(std::vector<Focus> &objects, std::vector<Occurrence> &entries, Distribution &out,
                   Limits limits, std::size_t &bytes) {
    std::ranges::sort(objects);
    out.objects = std::ranges::unique(objects).begin() - objects.begin();
    out.occurrences = entries.size();
    std::ranges::sort(entries);
    std::vector<Key> keys;
    for (std::size_t i = 0; i < entries.size();) {
        limits.check();
        auto label = std::get<0>(entries[i]);
        Distribution::Class row{label, 0, 0, 0};
        keys.clear();
        std::optional<Focus> previous;
        while (i < entries.size() && std::get<0>(entries[i]) == label) {
            auto [id, focus, key] = entries[i++];
            ++row.occurrences;
            keys.push_back(key);
            if (focus != previous) {
                ++row.objects;
                previous = focus;
            }
        }
        std::ranges::sort(keys);
        row.samples = std::ranges::unique(keys).begin() - keys.begin();
        limits.emit(out.classes.size() + 1);
        limits.charge(bytes, 1, sizeof(row));
        out.classes.push_back(row);
    }
}

} // namespace

Distribution summarize(const Snapshot &snapshot, const Selection &selection,
                       decltype(Document::layer) layer, Limits limits) {
    require(snapshot.version() == selection.version() &&
            layer <= decltype(Document::layer)::reference);
    limits.check(selection.items().size());
    Distribution out{.snapshot = snapshot.version()};
    std::vector<Occurrence> entries;
    std::vector<Focus> objects;
    auto items = selection.items();
    std::size_t bytes = 0;
    limits.charge(bytes, items.size(), sizeof(Subject));
    std::vector<Subject> sorted(items.begin(), items.end());
    std::ranges::sort(sorted);
    std::vector<bool> found;
    for (std::size_t i = 0; i < sorted.size();) {
        limits.check();
        auto first = i;
        auto ref = sorted[i].sample;
        while (i < sorted.size() && sorted[i].sample == ref) {
            ++i;
        }
        auto group = std::span<const Subject>(sorted).subspan(first, i - first);
        auto r = snapshot.find(ref.key);
        require(r && r->ref == ref);
        if (r->quarantined) {
            ++out.excluded;
            continue;
        }
        check_subjects(*r, group, selection.level(), found);
        count_sample(*r, group, selection.level(), layer, out);
        for (auto &a : r->labels) {
            limits.check();
            if (r->document(a.focus.document)->layer != layer) {
                continue;
            }
            if (selection.level() == Level::object &&
                !std::ranges::binary_search(group, Subject{ref, a.focus})) {
                continue;
            }
            limits.charge(bytes, 1, sizeof(Occurrence) + sizeof(Focus) + sizeof(Key));
            entries.emplace_back(a.label, a.focus, ref.key);
            objects.push_back(a.focus);
        }
    }
    if (out.incomparable) {
        out.timebase.reset();
        out.first.reset();
        out.last.reset();
    }
    count_classes(objects, entries, out, limits, bytes);
    return out;
}

Histogram::Histogram(Scale scale, Limits l) : scale_(std::move(scale)) {
    auto &edges = scale_.edges;
    l.check();
    std::size_t bytes = 0;
    l.charge(bytes, edges.size(), sizeof(double) + sizeof(Id));
    require(edges.size() >= 2);
    for (std::size_t i = 0; i < edges.size(); ++i) {
        require(std::isfinite(edges[i]) && (!i || edges[i] > edges[i - 1]));
    }
    bins_.resize(edges.size() - 1);
}

Id Histogram::count(Status s) const {
    require(s <= Status::excluded);
    return counts_[static_cast<std::size_t>(s)];
}

std::optional<double> Histogram::mean() const {
    if (!count()) {
        return {};
    }
    return static_cast<double>(mean_);
}

std::optional<double> Histogram::variance(bool sample) const {
    if (count() <= Id(sample)) {
        return {};
    }
    double result = static_cast<double>(m2_ / (count() - Id(sample)));
    if (!std::isfinite(result)) {
        throw std::overflow_error("Variance");
    }
    return result;
}

void Histogram::add(std::span<const Measure> values, Limits l) {
    l.check(values.size());
    Histogram batch(scale_, l);
    for (auto v : values) {
        l.check();
        require(v.status <= Status::excluded);
        if (v.status == Status::valid && !std::isfinite(v.value)) {
            v.status = Status::invalid;
        }
        ++batch.counts_[static_cast<std::size_t>(v.status)];
        if (v.status != Status::valid) {
            continue;
        }
        auto x = v.value;
        auto &edges = scale_.edges;
        if (x < edges.front()) {
            ++batch.below_;
        } else if (x > edges.back()) {
            ++batch.above_;
        } else {
            ++batch.bins_[x == edges.back() ? bins_.size() - 1
                                            : std::size_t(std::ranges::upper_bound(edges, x) -
                                                          edges.begin() - 1)];
        }
        batch.low_ = std::min(batch.low_.value_or(x), x);
        batch.high_ = std::max(batch.high_.value_or(x), x);
        auto delta = x - batch.mean_;
        batch.mean_ += delta / batch.count();
        batch.m2_ += delta * (x - batch.mean_);
    }
    merge(batch, l);
}

void Histogram::merge(const Histogram &other, Limits l) {
    require(scale_ == other.scale_);
    l.check();
    auto counts = counts_;
    for (std::size_t i = 0; i < counts.size(); ++i) {
        add_count(counts[i], other.counts_[i]);
    }
    auto mean = mean_, m2 = m2_;
    if (other.count()) {
        auto delta = other.mean_ - mean;
        if (!count()) {
            mean = other.mean_;
            m2 = other.m2_;
        } else {
            mean += delta * other.count() / counts[0];
            m2 += other.m2_ + delta * delta * count() * other.count() / counts[0];
        }
        if (!std::isfinite(mean) || !std::isfinite(m2)) {
            throw std::overflow_error("Numeric moments");
        }
        low_ = std::min(low_.value_or(*other.low_), *other.low_);
        high_ = std::max(high_.value_or(*other.high_), *other.high_);
    }
    counts_ = counts;
    mean_ = mean;
    m2_ = m2;
    below_ += other.below_;
    above_ += other.above_;
    for (std::size_t i = 0; i < bins_.size(); ++i) {
        bins_[i] += other.bins_[i];
    }
}

std::vector<Delta> compare(const Histogram &a, const Histogram &b, Limits limits) {
    require(a.scale() == b.scale());
    limits.emit(a.bins().size());
    std::size_t used = 0;
    limits.charge(used, a.bins().size(), sizeof(Delta));
    std::vector<Delta> result;
    result.reserve(a.bins().size());
    for (std::size_t i = 0; i < a.bins().size(); ++i) {
        limits.check();
        Id x = a.bins()[i], y = b.bins()[i];
        long double d = x > y ? -static_cast<long double>(x - y) : static_cast<long double>(y - x);
        result.push_back({x, y, d, x ? std::optional<long double>(d / x) : std::nullopt});
    }
    return result;
}

Slices slice(const Selection &sel, const Column &groups, const Column &values, const Scale &scale,
             std::size_t examples, Limits limits) {
    groups.validate(sel.version(), limits);
    values.validate(sel.version(), limits);
    require(groups.type == 2 && values.type == 4 && values.field == scale.field &&
            values.unit == scale.unit);
    limits.check(sel.items().size());
    std::size_t used = 0;
    using Point = std::pair<Id, Subject>;
    limits.charge(used, sel.items().size(), sizeof(Point) + sizeof(Measure));
    std::vector<Point> points;
    Slices out;
    for (auto s : sel.items()) {
        limits.check();
        auto g = groups.lookup(s);
        if (auto id = std::get_if<Id>(&g)) {
            points.emplace_back(*id, s);
        } else {
            ++out.unknown;
        }
    }
    std::ranges::sort(points);
    std::vector<Measure> batch;
    for (std::size_t i = 0; i < points.size();) {
        limits.emit(out.groups.size() + 1);
        limits.charge(used, 1, sizeof(Slice));
        limits.charge(used, scale.edges.size(), sizeof(Id) + sizeof(double));
        Id group = points[i].first;
        Slice row{group, Histogram(scale, limits), {}};
        batch.clear();
        while (i < points.size() && points[i].first == group) {
            limits.check();
            auto s = points[i++].second;
            auto value = values.lookup(s);
            if (auto x = std::get_if<double>(&value)) {
                batch.push_back({*x});
            } else {
                batch.push_back({0, Status::missing});
            }
            if (row.examples.size() < examples) {
                limits.charge(used, 1, sizeof(Subject));
                row.examples.push_back(s);
            }
        }
        row.values.add(batch, limits);
        out.groups.push_back(std::move(row));
    }
    return out;
}

} // namespace didpix::data
