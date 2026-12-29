#include <didpix/apps/doctor/spatial.hpp>
#include "inspection.hpp"
#include <didpix/scene/clock.hpp>
#include <algorithm>
#include <array>
#include <numeric>
#include <tuple>

namespace didpix::apps::doctor {

void points(Report &r, data::Ref sample, const scene::Attributes &attributes,
            std::span<const geo::Point3> coordinates, geo::Presence present) {
    r.require(sample);
    if (attributes.size() != coordinates.size() ||
        (!present.empty() && present.size() != coordinates.size())) {
        throw std::invalid_argument("Point evidence size mismatch");
    }
    Inspection check_run(r, Check::points, coordinates.size());
    std::array<geo::PointStatus, 256> status;
    for (std::size_t offset = 0; offset < coordinates.size();) {
        r.limits().check();
        auto n = std::min(status.size(), coordinates.size() - offset);
        geo::validate(coordinates.subspan(offset, n), std::span(status).first(n),
                      present.empty() ? present : present.subspan(offset, n));
        for (std::size_t i = 0; i < n; ++i) {
            if (status[i] == geo::PointStatus::nonfinite) {
                auto original = attributes.ref(offset + i);
                r.add(Rule::nonfinite, {sample, original.source.sensor, original.index});
            }
        }
        offset += n;
    }
}

void observations(Report &r, std::span<const Observation> rows, const scene::History &history,
                  const scene::Trajectory *motion, std::uint64_t max_gap_ns) {
    Inspection check_run(r, Check::observations, rows.size());
    const auto sensor = history.sensor();
    if (motion && motion->scene() != sensor.scene) {
        throw std::invalid_argument("Foreign trajectory");
    }
    std::size_t bytes = 0;
    r.limits().charge(bytes, rows.size(), sizeof(std::size_t));
    std::vector<std::size_t> order;
    order.reserve(rows.size());
    for (const auto &row : rows) {
        r.require(row.sample);
        if (row.source.scene != sensor.scene || row.source.sensor != sensor.id) {
            throw std::invalid_argument("Foreign sensor observation");
        }
        Location where{row.sample, sensor.id, row.source.sample};
        auto calibration = history.at(row.segment, row.time);
        if (!calibration) {
            r.add(Rule::missing_calibration, where);
        } else if (row.calibration && calibration->version != *row.calibration) {
            r.add(Rule::stale_calibration, where);
        }
        if (row.meters_per_unit && *row.meters_per_unit != sensor.frame.meters_per_unit) {
            r.add(Rule::units, where, *row.meters_per_unit, sensor.frame.meters_per_unit);
        }
        if (row.extent) {
            auto e = *row.extent;
            if (!e.width || !e.height || !e.depth ||
                (calibration && calibration->optics &&
                 (e.width != calibration->optics->size.width ||
                  e.height != calibration->optics->size.height))) {
                r.add(Rule::dimensions, where);
            }
        }
        if (motion && !motion->at(row.segment, row.time, max_gap_ns)) {
            r.add(Rule::missing_pose, where);
        }
        order.push_back(order.size());
    }
    // Sensor sample IDs are unique across takes. Equal times alone do not prove a repeat.
    std::ranges::sort(order, {},
                      [&](auto i) { return std::tuple{rows[i].source.sample, rows[i].sample}; });
    for (std::size_t i = 1; i < order.size(); ++i) {
        auto &a = rows[order[i - 1]], &b = rows[order[i]];
        if (a.source == b.source) {
            r.add(Rule::duplicate_sweep, {b.sample, sensor.id, b.source.sample, {}, a.sample});
        }
    }
}

void track(Report &r, data::Ref sample, ann::TrackId id, ann::ObjectId object,
           std::span<const ann::Keyframe> frames, std::uint64_t max_gap_ns) {
    r.require(sample);
    Inspection check_run(r, Check::track, frames.size());
    if (frames.empty()) {
        r.add(Rule::broken_track, {sample, id});
    }
    for (std::size_t i = 0; i < frames.size(); ++i) {
        r.limits().check();
        const auto &key = frames[i];
        bool broken = !key.shape || key.shape->object.id != object;
        if (i) {
            const auto &previous = frames[i - 1];
            broken |= key.at <= previous.at;
            if (previous.at.segment == key.at.segment &&
                previous.visibility != ann::Visibility::lost &&
                previous.visibility != ann::Visibility::outside) {
                broken |= scene::gap(previous.at.time, key.at.time) > max_gap_ns;
            }
        }
        if (broken) {
            r.add(Rule::broken_track, {sample, id, i});
        }
    }
}

} // namespace didpix::apps::doctor
