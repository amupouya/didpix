#include <didpix/fmt/loss.hpp>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace didpix::fmt {

namespace {

void validate(const FieldKey &key) {
    if (key.path.empty() || key.subject.kind > Entity::other) {
        throw std::invalid_argument("Invalid field identity");
    }
}

void validate(const Value &value) {
    if (auto p = std::get_if<double>(&value); p && !std::isfinite(*p)) {
        throw std::invalid_argument("Nonfinite field value");
    }
    if (auto p = std::get_if<Presence>(&value); p && *p > Presence::null) {
        throw std::invalid_argument("Invalid field presence");
    }
}

size_t text(const Value &value) {
    if (auto p = std::get_if<std::string>(&value)) {
        return p->size();
    }
    return 0;
}

} // namespace

Severity Finding::severity() const noexcept {
    if (change >= Change::unsupported) {
        return Severity::blocker;
    }
    if (change <= Change::reversible || recovery) {
        return Severity::info;
    }
    return Severity::decision;
}

Audit::Audit(ProfileKey target, size_t examples, data::Limits limits)
    : report_{std::move(target), {}, {}, false}, cap_(std::min(examples, limits.output)),
      limits_(limits) {
    limits_.check();
}

void Audit::add(std::span<const Finding> batch) {
    auto &t = report_.totals;
    limits_.check();
    if (batch.size() > limits_.rows - t.fields) {
        throw std::length_error("Finding count limit");
    }
    for (auto &f : batch) {
        if (!(t.fields % 1024)) {
            limits_.check();
        }
        validate(f.field);
        validate(f.before);
        validate(f.after);
        if (f.change > Change::invalid || (f.change != Change::exact && f.reason.empty()) ||
            (f.recovery && (f.change <= Change::reversible || f.change >= Change::unsupported))) {
            throw std::invalid_argument("Inconsistent field finding");
        }
        ++t.fields;
        ++t.by_change[static_cast<size_t>(f.change)];
        if (f.change <= Change::reversible) {
            continue;
        }
        t.blockers += f.severity() == Severity::blocker;
        t.decisions += f.severity() == Severity::decision;
        t.recovered += f.recovery.has_value();
        auto &s = f.field.subject;
        if (!samples_.contains(s.sample)) {
            limits_.charge(used_, 1, sizeof(s.sample));
            samples_.insert(s.sample);
        }
        if (s.object) {
            auto id = std::tuple(s.sample, s.document, *s.object);
            if (!objects_.contains(id)) {
                limits_.charge(used_, 1, sizeof(id));
                objects_.insert(id);
            }
        }
        if (report_.examples.size() < cap_) {
            limits_.charge(used_, 1, sizeof(Finding));
            for (auto n : {f.field.path.size(), f.reason.size(), f.units.size(), text(f.before),
                           text(f.after)}) {
                limits_.charge(used_, n, 1);
            }
            report_.examples.push_back(f);
        }
    }
}

Report Audit::finish(bool complete) && {
    limits_.check();
    report_.totals.samples = samples_.size();
    report_.totals.objects = objects_.size();
    report_.complete = complete;
    return std::move(report_);
}

Plan::Plan(ExportKey key, Report report, bool ready)
    : key_(std::move(key)), report_(std::move(report)), ready_(ready) {}

void Plan::require(const ExportKey &current) const {
    if (current != key_) {
        throw std::invalid_argument("Stale export plan");
    }
    if (!ready_) {
        throw std::logic_error("Incomplete or blocked export");
    }
}

Plan check(ExportKey key, std::span<const Finding> findings, std::span<const Finding> decisions,
           bool complete, size_t examples, data::Limits limits) {
    limits.check(findings.size());
    limits.check(decisions.size());
    limits.check(key.sidecars.size());
    auto &target = key.target;
    if (target.family.empty() || target.dialect.empty() || target.version.empty() ||
        target.modality.empty() || target.task.empty()) {
        throw std::invalid_argument("Incomplete destination profile");
    }
    size_t scratch = 0;
    limits.charge(scratch, key.sidecars.size(), sizeof(data::Version));
    auto sides = key.sidecars;
    std::ranges::sort(sides);
    if (std::ranges::adjacent_find(sides) != sides.end()) {
        throw std::invalid_argument("Duplicate sidecar");
    }
    limits.charge(scratch, decisions.size(), sizeof(size_t));
    std::vector<size_t> approved(decisions.size());
    std::iota(approved.begin(), approved.end(), size_t{0});
    auto decision = [&](size_t i) -> const FieldKey & { return decisions[i].field; };
    std::ranges::sort(approved, {}, decision);
    if (std::ranges::adjacent_find(approved, {}, decision) != approved.end()) {
        throw std::invalid_argument("Duplicate field decision");
    }
    for (auto &d : decisions) {
        if (d.severity() != Severity::decision) {
            throw std::invalid_argument("Field cannot be approved");
        }
    }
    // Charge all per-request state together, including the exact deduplication index.
    limits.charge(scratch, findings.size(), sizeof(size_t));
    std::vector<size_t> order(findings.size());
    std::iota(order.begin(), order.end(), size_t{0});
    auto field = [&](size_t i) -> const FieldKey & { return findings[i].field; };
    std::ranges::sort(order, {}, field);
    if (std::ranges::adjacent_find(order, {}, field) != order.end()) {
        throw std::invalid_argument("Duplicate field assessment");
    }
    limits.bytes -= scratch;
    Audit audit(target, examples, limits);
    audit.add(findings);
    auto report = std::move(audit).finish(complete);
    size_t matched = 0;
    for (auto i : order) {
        auto &f = findings[i];
        if (f.recovery && !std::ranges::binary_search(sides, *f.recovery)) {
            throw std::invalid_argument("Missing recovery sidecar");
        }
        if (f.severity() != Severity::decision) {
            continue;
        }
        if (matched < approved.size() && decisions[approved[matched]] == f) {
            ++matched;
        }
    }
    if (matched != approved.size()) {
        throw std::invalid_argument("Unmatched field decision");
    }
    bool ready = complete && !report.totals.blockers && matched == report.totals.decisions;
    limits.check();
    return Plan(std::move(key), std::move(report), ready);
}

} // namespace didpix::fmt
