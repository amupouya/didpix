#include <didpix/scene/sensor.hpp>
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <tuple>

namespace didpix::scene {

void validate(const Sensor &s) {
    if (s.kind > Kind::other) {
        throw std::invalid_argument("Unknown sensor kind");
    }
    (void)geo::Pose(s.frame, s.frame);
}

Series::Series(Sensor sensor, std::span<const Sample> samples) : sensor_(sensor) {
    validate(sensor);
    records_.reserve(samples.size());
    for (std::size_t i = 0; i < samples.size(); ++i) {
        // Keep the original row index alongside the converted timestamp so equal ticks remain
        // distinguishable after sorting.
        records_.push_back({samples[i], sensor.clock.stamp(samples[i].tick), i});
    }
    std::ranges::sort(records_, {}, [](const Record &r) {
        return std::tuple(r.sample.segment, r.time, r.sample.id);
    });
    ids_.resize(records_.size());
    std::iota(ids_.begin(), ids_.end(), std::size_t{0});
    auto key = [&](std::size_t i) { return records_[i].sample.id; };
    std::ranges::sort(ids_, {}, key);
    if (std::ranges::adjacent_find(ids_, {}, key) != ids_.end()) {
        throw std::invalid_argument("Duplicate sensor sample ID");
    }
    valid_.reserve(records_.size());
    for (std::size_t i = 0; i < records_.size(); ++i) {
        const auto &r = records_[i];
        if (!r.sample.available) {
            continue;
        }
        if (!valid_.empty()) {
            const auto &prev = records_[valid_.back()];
            if (prev.time == r.time && prev.sample.segment == r.sample.segment) {
                continue;
            }
        }
        valid_.push_back(i);
    }
}

std::span<const std::size_t> Series::eligible(Id segment) const & {
    auto group = std::ranges::equal_range(
        valid_, segment, {}, [&](std::size_t i) { return records_[i].sample.segment; });
    return {group.begin(), group.end()};
}

std::optional<Record> Series::find(Id sample) const {
    auto it = std::ranges::lower_bound(ids_, sample, {},
                                       [&](std::size_t i) { return records_[i].sample.id; });
    if (it == ids_.end() || records_[*it].sample.id != sample) {
        return {};
    }
    return records_[*it];
}

} // namespace didpix::scene
