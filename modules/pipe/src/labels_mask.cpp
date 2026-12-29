#include "labels.hpp"
#include <didpix/mask/measure.hpp>
#include <didpix/mask/regions.hpp>
#include <didpix/raster/contours.hpp>
#include <didpix/raster/fill.hpp>
#include <didpix/geo/warp.hpp>
#include <cmath>

namespace didpix::pipe {

namespace {

// A run crop is exact only for an integer translation with matching bounds.
std::optional<mask::Window> crop_window(const Placement &placement) {
    if (!placement.source || placement.target) {
        return {};
    }
    const auto box = *placement.source;
    if (std::trunc(box.x1) != box.x1 || std::trunc(box.y1) != box.y1 || box.x1 < 0 || box.y1 < 0 ||
        box.x2 > placement.input.width || box.y2 > placement.input.height ||
        box.x2 - box.x1 != placement.output.width || box.y2 - box.y1 != placement.output.height ||
        placement.map.matrix() != geo::crop({box.x1, box.y1}).matrix()) {
        throw std::invalid_argument("Invalid run crop");
    }
    return mask::rect(box.x1, box.y1, box.x2, box.y2);
}

} // namespace

Derived label_mask(const Label &label, const Placement &placement, LabelLimits limits) {
    detail::check(limits);
    const auto region = std::get_if<ann::Region>(&label.shape.geometry);
    const mask::Shape input{placement.input.width, placement.input.height};
    const mask::Shape output{placement.output.width, placement.output.height};
    if (!region || region->cells.shape() != input ||
        label.shape.space.kind != ann::SpaceKind::edges || !output.width || !output.height ||
        !limits.shapes) {
        throw std::invalid_argument("Incompatible planar mask");
    }
    auto result = detail::derived(label);
    auto &measurement = result.evidence;
    if (region->cells.spans().empty()) {
        return result;
    }

    if (const auto crop = crop_window(placement)) {
        const auto total = mask::count(region->cells, limits.stop);
        auto cells = mask::extract(region->cells, *crop, limits.runs, limits.stop);
        const auto visible = mask::count(cells, limits.stop);
        measurement.visibility = double(visible) / total;
        measurement.size = double(visible);
        if (visible) {
            result.geometry = ann::Region{std::move(cells), region->kind, region->segment};
        }
        return result;
    }

    // Measure continuous area before rasterization so a subpixel feature
    // cannot be mistaken for an object entirely outside the destination.
    const auto polygons = raster::contours(region->cells, mask::full(input),
                                           {limits.runs, limits.vertices}, limits.stop);
    auto clipped = geo::warp_clip(placement.map, polygons, detail::support(placement));
    measurement.visibility = clipped.fraction;
    measurement.size = 0;
    if (!clipped.pieces.empty()) {
        const raster::Fill fill(clipped.pieces, output, limits.vertices, limits.stop);
        auto cells = fill.runs(mask::full(output), limits.runs, limits.stop);
        measurement.size = double(mask::count(cells, limits.stop));
        if (!cells.spans().empty()) {
            result.geometry = ann::Region{std::move(cells), region->kind, region->segment};
        }
    }
    return result;
}

} // namespace didpix::pipe
