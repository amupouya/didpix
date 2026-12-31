#include <didpix/apps/autolabel/scope.hpp>
#include <stdexcept>

namespace didpix::apps::autolabel {
namespace {
Exclusion inspect(Member &m, const data::Sample &sample, Access permission) {
    auto &source = m.source;
    const auto *slot = sample.role(source.role);
    if (!permission.permitted) {
        return Exclusion::denied;
    }
    if (permission.holdout) {
        return Exclusion::protected_split;
    }
    if (permission.locked) {
        return Exclusion::locked;
    }
    if (!slot || !slot->asset || slot->state != data::Availability::available) {
        return Exclusion::unavailable;
    }
    source.asset = *slot->asset;
    source.frame = slot->frame;
    source.timebase = slot->timebase;
    source.segment = slot->segment;
    source.tick = slot->tick;
    source.sensor = slot->source;
    source.calibration = slot->calibration;
    source.coordinates = slot->coordinates;
    source.interval = slot->interval;
    source.stream = slot->stream;
    source.time = slot->time;
    source.sync = slot->sync;
    source.elements = slot->elements;
    source.units = slot->units;
    if (auto doc = sample.document(source.document); doc && doc->layer != ann::Layer::annotation) {
        return Exclusion::denied;
    }
    for (const auto &c : sample.coverage) {
        // Partial scopes are evaluated at decision time with exact overlap evidence.
        if (c.document != source.document || c.scope) {
            continue;
        }
        m.file = c.file;
        m.examination = c.state;
        if (c.ignored) {
            return Exclusion::ignored;
        }
        if (c.state == ann::Examination::negative) {
            return Exclusion::negative;
        }
    }
    return permission.reviewed && !permission.allow_reviewed ? Exclusion::reviewed
                                                             : Exclusion::none;
}
} // namespace

std::vector<Member> plan(const data::Snapshot &snapshot, const data::Selection &selection,
                         data::Id role, data::Id document, std::span<const Access> access,
                         data::Limits limits) {
    if (selection.version() != snapshot.version() || selection.items().size() != access.size()) {
        throw std::invalid_argument("Selection version or access count mismatch");
    }
    size_t bytes = 0;
    limits.charge(bytes, access.size(), sizeof(Member));
    limits.bytes -= bytes;
    limits.check(access.size());
    limits.emit(access.size());
    // Object resolution needs the provider's ambiguity index. Plain sample and
    // observation selections can use the same snapshot lookup for all fields.
    const auto objects = selection.level() == data::Level::object
                             ? selection.resolve(snapshot, limits)
                             : std::vector<data::Resolved>{};
    std::vector<Member> out;
    out.reserve(access.size());
    for (const auto &s : selection.items()) {
        limits.check();
        const auto i = out.size();
        Member m{{snapshot.version(),
                  s,
                  {},
                  s.object ? s.object->document : document,
                  s.role.value_or(role)},
                 Exclusion::stale};
        const auto *sample = snapshot.find(s.sample.key);
        const auto state = objects.empty() ? data::Resolution::unchanged : objects[i].state;
        if (!sample || sample->quarantined || state == data::Resolution::removed ||
            state == data::Resolution::unavailable) {
            m.reason = Exclusion::unavailable;
        } else if (sample->ref == s.sample && state == data::Resolution::unchanged) {
            m.reason = inspect(m, *sample, access[i]);
        }
        out.push_back(std::move(m));
    }
    return out;
}
} // namespace didpix::apps::autolabel
