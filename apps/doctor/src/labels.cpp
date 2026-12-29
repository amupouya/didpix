#include <didpix/apps/doctor/labels.hpp>
#include "inspection.hpp"
#include <algorithm>
#include <tuple>

namespace didpix::apps::doctor {
namespace {

// Collect only the current document's assignments. The caller reuses the
// workspace across rows. Sort by identity so duplicates need no pair scan.
void check_classes(Report &report, const data::Sample &row, const ann::Schema &schema,
                   std::vector<data::Label> &items) {
    std::ranges::sort(items, {}, [](const auto &l) { return std::tuple{l.focus, l.label}; });
    for (std::size_t i = 0; i < items.size();) {
        const auto focus = items[i].focus;
        Location where{row.ref, focus.document, {}, focus};
        const auto first = i;
        for (; i < items.size() && items[i].focus == focus; ++i) {
            report.limits().check();
            where.detail = items[i].label;
            if (i != first && items[i].label == items[i - 1].label) {
                report.add(Rule::duplicate_label, where);
            } else if (!schema.find(items[i].label)) {
                report.add(Rule::unknown_class, where);
            }
        }
        auto count = i - first;
        if (count > schema.count().max || (row.labels_complete && count < schema.count().min)) {
            where.detail.reset();
            report.add(Rule::cardinality, where, double(count));
        }
    }
}

void inspect_coverage(Report &report, const data::Sample &row, data::Id document, bool required,
                      bool positive) {
    bool seen = false;
    for (const auto &c : row.coverage) {
        if (c.document != document) {
            continue;
        }
        seen = true;
        Location where{row.ref, document, c.scope ? std::optional(c.scope->id) : std::nullopt};
        if (c.file == ann::LabelFile::missing && required) {
            report.add(Rule::missing_label, where);
        }
        if (c.ignored) {
            continue;
        }
        if (c.state == ann::Examination::negative) {
            if (c.scope || !row.labels_complete) {
                report.add(Rule::unknown_coverage, where);
            } else if (positive) {
                report.add(Rule::negative_conflict, where);
            }
        } else if (c.state == ann::Examination::unseen || c.state == ann::Examination::partial ||
                   (c.file == ann::LabelFile::empty && !positive)) {
            report.add(Rule::unknown_coverage, where);
        }
        if (!c.scope && positive && c.file == ann::LabelFile::empty) {
            report.add(Rule::invalid_label, where);
        }
    }
    if (!seen) {
        report.add(Rule::unknown_coverage, {row.ref, document});
    }
}

} // namespace

void labels(Report &report, const data::Snapshot &snapshot, const ann::Schema &schema,
            bool require_files) {
    if (snapshot.version() != report.version()) {
        throw std::invalid_argument("Stale label snapshot");
    }
    auto limits = report.limits();
    Inspection check_run(report, Check::labels, snapshot.size());
    if (!snapshot.manifest().complete) {
        report.incomplete();
    }
    std::vector<data::Label> items;
    for (std::size_t b = 0; b < snapshot.blocks(); ++b) {
        for (const auto &row : snapshot.block(b).rows()) {
            limits.check();
            bool present = false;
            items.clear();
            std::size_t bytes = 0;
            limits.charge(bytes, row.labels.size(), sizeof(data::Label));
            items.reserve(row.labels.size());
            for (const auto &doc : row.documents) {
                if (doc.layer != ann::Layer::annotation) {
                    continue;
                }
                present = true;
                auto id = doc.head.id;
                if (doc.schema != schema.version()) {
                    report.add(Rule::stale_schema, {row.ref, id});
                }
                bool positive = false;
                for (const auto &label : row.labels) {
                    if (label.focus.document != id) {
                        continue;
                    }
                    positive |= !label.uncertain;
                    if (doc.schema == schema.version()) {
                        items.push_back(label);
                    }
                }
                inspect_coverage(report, row, id, require_files, positive);
            }
            if (!present && require_files) {
                report.add(Rule::missing_label, {row.ref});
            }
            check_classes(report, row, schema, items);
        }
    }
}

void coverage(Report &report, data::Ref sample, data::Id document, const ann::Coverage &scope,
              const ann::Schema &schema, std::span<const ann::Fact> facts, bool exhaustive) {
    report.require(sample);
    if (scope.scope.sample != sample.key.id) {
        throw std::invalid_argument("Foreign coverage scope");
    }
    Inspection check_run(report, Check::coverage, facts.size());
    const auto state = ann::assess(scope, schema, facts, exhaustive, report.limits().stop);
    Location where{sample, document, state.witness};
    if (scope.file == ann::LabelFile::missing) {
        report.add(Rule::missing_label, where);
    }
    if (state.reason == ann::Exclusion::positive) {
        report.add(Rule::negative_conflict, where);
    } else if (!state.eligible() && !scope.ignored && scope.state != ann::Examination::complete) {
        report.add(Rule::unknown_coverage, where);
    }
}

} // namespace didpix::apps::doctor
