#pragma once

/// @file
/// @brief Inspect original geometry without normalizing or repairing it.

#include <didpix/apps/doctor/report.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/geo/boxes.hpp>

namespace didpix::apps::doctor {

/// One box annotation in the batch's shared media space. Keep the original
/// shape ID and object revision for a later checked repair preview.
struct Box {
    data::Focus focus;
    data::Id id, label;
    geo::XYXY value;
};

/// One sample and source per batch. Count exact duplicates only within a
/// document and class. Thresholds refer to original area before clipping.
void boxes(Report &report, data::Ref sample, std::span<const Box> items, geo::XYXY bounds,
           double min_area = 0);

/// Validate attachments against a shared source and coordinate convention.
/// Smallness uses planar area, occupied cells or cuboid volume as applicable.
struct Minimum {
    double area = 0, volume = 0;
    data::Id cells = 0;
};

void shapes(Report &report, data::Ref sample, data::Id document,
            std::span<const ann::Attachment> items, const ann::ShapeSource &source,
            Minimum minimum = {});

} // namespace didpix::apps::doctor
