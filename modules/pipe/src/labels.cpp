#include "labels.hpp"
#include <didpix/geo/warp.hpp>
#include <algorithm>

namespace didpix::pipe {

namespace {

void region(Derived &output, geo::VisibleRegion visible) {
    output.evidence.visibility = visible.fraction;
    if (!visible.pieces.empty()) {
        output.evidence.size = geo::area(visible.pieces);
        output.geometry = std::move(visible.pieces);
    } else if (visible.fraction) {
        output.evidence.size = 0;
    }
}

void box(Derived &output, const geo::WarpedBox &mapped, geo::XYXY window) {
    // Ordinary crops and resizes need only four bounds. Preserve the exact
    // polygon for a projected or rotated box instead of fitting an envelope.
    if (!mapped.axis_aligned) {
        region(output, geo::clip(mapped, window));
        return;
    }
    const auto clipped = geo::clip(mapped.envelope, window);
    output.evidence.visibility = clipped.visibility;
    output.evidence.size = clipped.box ? geo::measure(*clipped.box).area : 0;
    if (clipped.box) {
        output.geometry = *clipped.box;
    }
}

void joints(Derived &output, const ann::Joints2 &input, const Placement &placement,
            const ann::Skeleton *mirror, const LabelLimits &limits) {
    ann::Joints2 visible;
    visible.reserve(input.size());
    const auto window = detail::support(placement);
    for (const auto &joint : input) {
        detail::check(limits);
        auto id = joint.id;
        if (mirror) {
            const auto index = mirror->index(id);
            if (!index) {
                throw std::invalid_argument("Unknown mirror landmark");
            }
            id = mirror->points()[mirror->flip()[*index]].id;
        }
        const auto mapped = geo::map_point(placement.map, joint.point);
        if (mapped.side && geo::contains(window, mapped.point.x, mapped.point.y)) {
            visible.push_back({id, mapped.point});
        } else {
            output.outside.push_back(id);
        }
    }
    if (!input.empty()) {
        output.evidence.visibility = double(visible.size()) / input.size();
    }
    if (!visible.empty()) {
        output.geometry = std::move(visible);
    }
}

void line(Derived &output, const ann::Line &input, const Placement &placement) {
    std::vector<geo::PathClip<geo::Point2>> segments(input.size());
    geo::warp_clip(placement.map, input, detail::support(placement), segments);
    // A path can leave the window and re-enter. Never connect the two
    // exposed endpoints across an invisible part of the source.
    ann::Line *piece = nullptr;
    for (const auto &segment : segments) {
        if (segment.kind != geo::HitKind::interval) {
            continue;
        }
        if (!piece || segment.starts_piece || piece->back() != segment.first) {
            if (!output.geometry) {
                output.geometry = ann::Line{};
                piece = &std::get<ann::Line>(*output.geometry);
            } else {
                piece = &output.fragments.emplace_back();
            }
            piece->push_back(segment.first);
        }
        piece->push_back(segment.last);
    }
}

void charge(size_t &remaining, size_t count) {
    if (count > remaining) {
        throw std::length_error("Label vertex budget exceeded");
    }
    remaining -= count;
}

Derived planar(const Label &label, const Placement &placement, const ann::Skeleton *mirror,
               LabelLimits &limits) {
    if (label.shape.space.kind != ann::SpaceKind::edges) {
        throw std::invalid_argument("Image labels require edge coordinates");
    }
    Derived result = detail::derived(label);
    const auto &geometry = label.shape.geometry;
    const auto window = detail::support(placement);
    if (const auto rectangle = std::get_if<geo::XYXY>(&geometry)) {
        const auto issue = geo::validate(*rectangle).issue;
        if (issue == geo::BoxIssue::nonfinite) {
            throw std::invalid_argument("Nonfinite box");
        }
        if (issue == geo::BoxIssue::none) {
            box(result, geo::warp(placement.map, *rectangle), window);
        }
    } else if (const auto oriented = std::get_if<geo::OBB>(&geometry)) {
        box(result, geo::warp(placement.map, *oriented), window);
    } else if (const auto polygons = std::get_if<geo::Polys>(&geometry)) {
        for (const auto &polygon : *polygons) {
            charge(limits.vertices, polygon.shell.size());
            for (const auto &hole : polygon.holes) {
                charge(limits.vertices, hole.size());
            }
        }
        region(result, geo::warp_clip(placement.map, *polygons, window));
    } else if (const auto path = std::get_if<ann::Line>(&geometry)) {
        charge(limits.vertices, path->size());
        line(result, *path, placement);
    } else if (const auto landmarks = std::get_if<ann::Joints2>(&geometry)) {
        charge(limits.vertices, landmarks->size());
        joints(result, *landmarks, placement, mirror, limits);
    } else if (std::holds_alternative<ann::Region>(geometry)) {
        result = label_mask(label, placement, limits);
        if (result.geometry) {
            limits.runs -= std::get<ann::Region>(*result.geometry).cells.spans().size();
        }
    } else {
        throw std::invalid_argument("Expected a planar annotation");
    }
    return result;
}

} // namespace

std::vector<Derived> labels(std::span<const Label> input, const Placement &placement,
                            const ann::Skeleton *mirror, LabelLimits limits) {
    detail::check(limits);
    if (input.size() > limits.shapes) {
        throw std::length_error("Label batch exceeds budget");
    }
    if (!placement.input.width || !placement.input.height || !placement.output.width ||
        !placement.output.height) {
        throw std::invalid_argument("Empty image frame");
    }
    std::vector<Derived> result;
    result.reserve(input.size());
    for (const auto &label : input) {
        detail::check(limits);
        result.push_back(planar(label, placement, mirror, limits));
    }
    return result;
}

std::vector<Verdict> evaluate(std::span<const Derived> rows, ann::SchemaVersion schema,
                              const ann::Policy &policy, LabelLimits limits) {
    detail::check(limits);
    if (schema != policy.schema()) {
        throw std::invalid_argument("Stale policy schema");
    }
    if (rows.size() > limits.shapes) {
        throw std::length_error("Too many policy inputs");
    }
    std::vector<Verdict> result;
    result.reserve(rows.size());
    for (const auto &row : rows) {
        detail::check(limits);
        const auto &evidence = row.evidence;
        const auto &witness = evidence.witness;
        auto decision = policy.decide(
            {witness.object.id, witness.category, evidence.visibility, evidence.size});
        result.push_back({witness, policy.version(), decision});
    }
    return result;
}

} // namespace didpix::pipe
