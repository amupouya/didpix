#include <didpix/apps/inference/evidence.hpp>

namespace didpix::apps::inference {

namespace {
void check(const Pin &pin, Key key, const std::shared_ptr<const predict::Profile> &p) {
    if (!p || pin.key != key || pin.context.schema != p->classes.version() || pin.digest.empty() ||
        pin.digest != p->recipe.digest || p->runtime.digest != pin.digest ||
        p->runtime.files != p->recipe.files) {
        throw std::invalid_argument("Stale frame, schema or detector identity");
    }
}
} // namespace

Evidence::Evidence(Batch batch, std::vector<Pin> pins, Policy policy, std::stop_token stop)
    : delivery_(std::move(batch)), pins_(std::move(pins)) {
    const auto &b = std::get<Batch>(delivery_);
    if (!size() || b.keys.size() != size() || b.predictions.size() != size()) {
        throw std::invalid_argument("Incomplete evidence roster");
    }
    (void)b.stages.work();
    decisions_.reserve(size());
    for (size_t i = 0; i < size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Evidence cancelled");
        }
        check(pins_[i], b.keys[i], b.profile);
        const auto &p = b.predictions[i];
        const auto origin = p.path.origin();
        if (origin.source != b.keys[i].source || origin.revision != b.keys[i].revision) {
            throw std::invalid_argument("Wrong coordinate mapping");
        }
        for (const auto &r : p.regions) {
            if (r.origin != origin || r.tile != p.tile) {
                throw std::invalid_argument("Wrong prediction origin");
            }
        }
        decisions_.push_back(tune(*b.profile, p.regions, policy, stop));
    }
}

Evidence::Evidence(Mosaic m, Pin pin) : delivery_(std::move(m)), pins_{std::move(pin)} {
    const auto &result = std::get<Mosaic>(delivery_);
    check(pins_[0], result.key, result.profile);
    if (result.windows.empty() || result.batches.empty()) {
        throw std::invalid_argument("Incomplete mosaic");
    }
    for (const auto &t : result.batches) {
        (void)t.work();
    }
    for (const auto &r : result.regions) {
        if (r.origin.source != result.key.source || r.origin.revision != result.key.revision ||
            !r.tile || r.tile > result.windows.size()) {
            throw std::invalid_argument("Unknown mosaic tile");
        }
    }
    for (auto i : result.decision.selection.kept) {
        if (i >= result.regions.size()) {
            throw std::invalid_argument("Unknown mosaic row");
        }
    }
}

const predict::Profile &Evidence::profile() const & {
    return *std::visit([](const auto &value) { return value.profile.get(); }, delivery_);
}

std::span<const predict::Region> Evidence::rows(size_t i) const & {
    (void)pin(i);
    if (auto batch = std::get_if<Batch>(&delivery_)) {
        return batch->predictions[i].regions;
    }
    return std::get<Mosaic>(delivery_).regions;
}

const Decision &Evidence::decision(size_t i) const & {
    (void)pin(i);
    if (auto m = std::get_if<Mosaic>(&delivery_)) {
        return m->decision;
    }
    return decisions_[i];
}

} // namespace didpix::apps::inference
