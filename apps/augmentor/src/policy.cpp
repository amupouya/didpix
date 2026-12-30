#include <didpix/apps/augmentor/policy.hpp>

namespace didpix::apps::augmentor {

namespace {
int priority(ann::Action action) {
    switch (action) {
    case ann::Action::drop:
        return 3;
    case ann::Action::review:
        return 2;
    case ann::Action::ignore:
        return 1;
    case ann::Action::keep:
        return 0;
    }
    throw std::invalid_argument("Invalid action");
}
} // namespace

Assessment assess(const Evidence &e, ann::SchemaVersion schema, const ann::Policy &policy,
                  data::Limits limits) {
    if (schema != policy.schema() || e.original.size() != e.rows.size()) {
        throw std::invalid_argument("Incompatible schema or evidence");
    }
    limits.check(e.rows.size());
    limits.check(e.events.size());
    limits.emit(e.rows.size());
    size_t bytes = 0;
    limits.charge(bytes, e.rows.size(), sizeof(Outcome));
    Assessment out{e.source, e.recipe, e.seed, schema, policy.version(), {}};
    out.rows.reserve(e.rows.size());
    for (size_t i = 0; i < e.rows.size(); ++i) {
        limits.check();
        auto &w = e.rows[i].evidence.witness;
        auto footprint = e.original[i];
        ann::Decision decision{w.object.id, w.category, ann::Action::keep, ann::Reason::passed};
        if (e.events.empty()) {
            decision = policy.decide({w.object.id, w.category, 1., footprint.area});
        }
        out.rows.push_back({w, footprint, decision, {}, false, 1., footprint.area});
    }
    for (auto &event : e.events) {
        if (out.stages.empty() || out.stages.back() != event.stage) {
            limits.charge(bytes, 1, sizeof(data::Id));
            out.stages.push_back(event.stage);
        }
        limits.check();
        auto &row = out.rows.at(event.row);
        if (row.dropped()) {
            continue;
        }
        auto &w = row.witness;
        auto d = policy.decide({w.object.id, w.category, event.visibility, event.size});
        if (!row.stage || event.lost || priority(d.action) > priority(row.decision.action)) {
            row.decision = d;
            row.stage = event.stage;
            row.lost = event.lost;
            row.visibility = event.visibility;
            row.size = event.size;
        }
    }
    return out;
}

} // namespace didpix::apps::augmentor
