#pragma once

/// @file
/// @brief Original point, sensor, calibration and track diagnostics.

#include <didpix/apps/doctor/report.hpp>
#include <didpix/ann/track.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/scene/attr.hpp>
#include <didpix/scene/calib.hpp>

namespace didpix::apps::doctor {

/// Keep original element IDs through subsets and reordered cloud previews.
/// Missing records do not imply nonfinite measurements.
void points(Report &report, data::Ref sample, const scene::Attributes &attributes,
            std::span<const geo::Point3> coordinates, geo::Presence present = {});

struct Observation {
    data::Ref sample;
    scene::Source source;
    scene::Id segment;
    scene::Time time;
    std::optional<scene::Id> calibration;
    std::optional<double> meters_per_unit;
    std::optional<data::Extent> extent;
};

/// One sensor per call. A trajectory is required only for a moving rig.
/// Never substitute a later calibration for a gap or mismatched version.
void observations(Report &report, std::span<const Observation> rows, const scene::History &history,
                  const scene::Trajectory *motion = nullptr, std::uint64_t max_gap_ns = 0);

/// Examine raw keyframes in source order before Track construction. Segment
/// changes delimit takes. No interpolation or edits occur during inspection.
void track(Report &report, data::Ref sample, ann::TrackId id, ann::ObjectId object,
           std::span<const ann::Keyframe> frames, std::uint64_t max_gap_ns);

} // namespace didpix::apps::doctor
