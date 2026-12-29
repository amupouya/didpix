#include <didpix/apps/doctor/labels.hpp>
#include "inspection.hpp"
#include <algorithm>
#include <tuple>

namespace didpix::apps::doctor {
namespace {

// Collect only assignments on the pinned schema. The caller reuses the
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

// One index per sample prevents a full label and coverage scan per document.
struct DocumentState {
    data::Id id;
    bool stale, positive = false, uncertain = false, seen = false;
};

DocumentState *lookup(std::vector<DocumentState> &docs, data::Id id) {
    auto it = std::ranges::lower_bound(docs, id, {}, &DocumentState::id);
    return it != docs.end() && it->id == id ? &*it : nullptr;
}

void inspect_coverage(Report &report, const data::Sample &row, const data::Coverage &c,
                      DocumentState &doc, bool required) {
    doc.seen = true;
    Location where{row.ref, doc.id, c.scope ? std::optional(c.scope->id) : std::nullopt};
    if (c.file == ann::LabelFile::missing && required) {
        report.add(Rule::missing_label, where);
    }
    if (c.ignored) {
        return;
    }
    if (c.state == ann::Examination::negative) {
        if (!c.scope && doc.positive) {
            report.add(Rule::negative_conflict, where);
        } else if (c.scope || !row.labels_complete || doc.uncertain) {
            report.add(Rule::unknown_coverage, where);
        }
    } else if (c.state == ann::Examination::unseen || c.state == ann::Examination::partial ||
               (c.file == ann::LabelFile::empty && !doc.positive)) {
        report.add(Rule::unknown_coverage, where);
    }
    if (!c.scope && doc.positive && c.file == ann::LabelFile::empty) {
        report.add(Rule::invalid_label, where);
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
    std::vector<DocumentState> docs;
    for (std::size_t b = 0; b < snapshot.blocks(); ++b) {
        for (const auto &row : snapshot.block(b).rows()) {
            limits.check();
            docs.clear();
            items.clear();
            std::size_t bytes = 0;
            limits.charge(bytes, row.documents.size(), sizeof(DocumentState));
            limits.charge(bytes, row.labels.size(), sizeof(data::Label));
            docs.reserve(row.documents.size());
            items.reserve(row.labels.size());
            for (const auto &doc : row.documents) {
                if (doc.layer != ann::Layer::annotation) {
                    continue;
                }
                docs.push_back({doc.head.id, doc.schema != schema.version()});
                if (docs.back().stale) {
                    report.add(Rule::stale_schema, {row.ref, doc.head.id});
                }
            }
            if (docs.empty()) {
                if (require_files) {
                    report.add(Rule::missing_label, {row.ref});
                }
                continue;
            }
            std::ranges::sort(docs, {}, &DocumentState::id);
            for (const auto &label : row.labels) {
                limits.check();
                if (auto doc = lookup(docs, label.focus.document)) {
                    doc->positive |= !label.uncertain;
                    doc->uncertain |= label.uncertain;
                    if (!doc->stale) {
                        items.push_back(label);
                    }
                }
            }
            for (const auto &c : row.coverage) {
                limits.check();
                if (auto doc = lookup(docs, c.document)) {
                    inspect_coverage(report, row, c, *doc, require_files);
                }
            }
            for (const auto &doc : docs) {
                if (!doc.seen) {
                    report.add(Rule::unknown_coverage, {row.ref, doc.id});
                }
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
