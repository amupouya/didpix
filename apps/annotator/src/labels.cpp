#include <didpix/apps/annotator/labels.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::annotator {

void check_policy(const ann::Document &document, const ann::Batch &batch) {
    for (const auto &change : batch.changes) {
        if (!change.policy) {
            continue;
        }
        const auto *record = change.replacement ? &*change.replacement : document.find(change.id);
        if (!record || std::ranges::find(record->object.labels, change.policy->label,
                                         &ann::Label::id) == record->object.labels.end()) {
            throw std::invalid_argument("Policy decision refers to an unrelated class");
        }
    }
}

ann::Object label(const ann::Schema &schema, ann::SampleId sample, ann::ObjectId id,
                  std::vector<ann::Label> labels, ann::Subject subject, ann::AttrBudget budget) {
    ann::Object result{{id, 0}, sample, schema.version(), std::move(labels), subject};
    ann::validate(result, schema, budget);
    return result;
}

ann::ClassId favorite(const ann::Schema &schema, std::span<const std::string_view> names,
                      unsigned slot) {
    if (!slot || slot > 9 || slot > names.size()) {
        throw std::out_of_range("Unassigned favorite");
    }
    auto item = schema.resolve(names[slot - 1]);
    if (!item) {
        throw std::invalid_argument("Unknown class shortcut");
    }
    return item->id;
}

Examination examine(ann::Coverage scope, ann::Examination state, const ann::Schema &schema,
                    std::span<const ann::Fact> evidence, bool exhaustive, std::stop_token stop) {
    if (state > ann::Examination::negative) {
        throw std::invalid_argument("Invalid examination state");
    }
    scope.state = state;
    auto eligible = ann::assess(scope, schema, evidence, exhaustive, stop);
    if (state == ann::Examination::negative && !eligible.eligible()) {
        throw std::invalid_argument("Negative has insufficient or conflicting evidence");
    }
    return {std::move(scope), eligible};
}

} // namespace didpix::apps::annotator
