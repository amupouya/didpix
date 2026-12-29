#include <didpix/ann/visibility.hpp>
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace didpix::ann {

Display resolve(const Observation &v, std::optional<scene::Id> calibration) {
    if ((v.authored && v.authored->state > Visibility::lost) ||
        (v.projection && (!v.sample || v.projection->sight > scene::Sight::outside))) {
        throw std::invalid_argument("Invalid observation evidence");
    }

    // An outdated projection cannot establish visibility. A human observation remains valid and
    // still carries the stale-calibration flag.
    const bool stale = v.projection && v.projection->calibration != calibration;
    if (v.authored) {
        return {v.authored->state, VisibilitySource::human, !v.sample, stale};
    }
    if (!v.projection || stale) {
        return {Visibility::unknown, VisibilitySource::none, !v.sample, stale};
    }
    switch (v.projection->sight) {
    case scene::Sight::visible:
        return {Visibility::visible, VisibilitySource::projection, false, false};
    case scene::Sight::outside:
    case scene::Sight::behind:
        return {Visibility::outside, VisibilitySource::projection, false, false};
    default:
        return {Visibility::unknown, VisibilitySource::projection, false, false};
    }
}

Views::Views(std::vector<Observation> rows) : rows_(std::move(rows)) {
    for (const auto &v : rows_) {
        (void)resolve(v, {});
    }
    std::ranges::sort(rows_, {}, &Observation::key);
    if (std::ranges::adjacent_find(rows_, {}, &Observation::key) != rows_.end()) {
        throw std::invalid_argument("Duplicate observation key");
    }
}

const Observation *Views::find(const ViewKey &key) const & noexcept {
    auto it = std::ranges::lower_bound(rows_, key, {}, &Observation::key);
    return it != rows_.end() && it->key == key ? &*it : nullptr;
}

Observation Views::refresh(const ViewKey &key, std::optional<scene::Id> sample,
                           std::optional<Evidence> evidence) const {
    auto old = find(key);
    if (!old) {
        throw std::out_of_range("Unknown observation");
    }
    Observation updated{key, sample, old->authored, evidence};
    (void)resolve(updated, {});
    return updated;
}

} // namespace didpix::ann
