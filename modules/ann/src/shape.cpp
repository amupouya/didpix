#include <didpix/ann/shape.hpp>
#include <didpix/mask/dense.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace didpix::ann {

namespace {

void require(bool ok) {
    if (!ok) {
        throw std::invalid_argument("Invalid annotation geometry or source");
    }
}

template <class Range>
bool ordered(const Range &range) {
    return std::ranges::is_sorted(range) && std::ranges::adjacent_find(range) == range.end();
}

template <class P>
void joints(const std::vector<Joint<P>> &points, const Skeleton *skeleton) {
    require(!points.empty());
    std::vector<LandmarkId> keys;
    keys.reserve(points.size());
    for (const auto &[id, p] : points) {
        require(std::isfinite(p.x) && std::isfinite(p.y));
        if constexpr (requires { p.z; }) {
            require(std::isfinite(p.z));
        }
        if (skeleton) {
            require(skeleton->index(id).has_value());
        }
        keys.push_back(id);
    }

    // Duplicate joint IDs would make a later skeleton lookup ambiguous, even if the positions
    // coincide.
    std::ranges::sort(keys);
    require(std::ranges::adjacent_find(keys) == keys.end());
    if (skeleton) {
        for (const auto &point : skeleton->points()) {
            if (point.required) {
                require(std::ranges::binary_search(keys, point.id));
            }
        }
    }
}

void region_contract(const Region &region) {
    require(region.kind <= MaskKind::volume &&
            (region.kind == MaskKind::panoptic) == region.segment.has_value());
    require(region.kind == MaskKind::volume || region.cells.shape().depth == 1);
}

} // namespace

Elements::Elements(scene::Source source, Element kind, std::uint64_t count)
    : source_(source), kind_(kind), count_(count) {
    require(kind <= Element::face);
}

Elements::Elements(scene::Source source, Element kind, std::vector<std::uint64_t> ids)
    : Elements(source, kind, 0) {
    std::ranges::sort(ids);
    require(std::ranges::adjacent_find(ids) == ids.end());
    ids_ = std::move(ids);
}

bool Elements::contains(scene::Ref ref, Element kind) const {
    return ref.source == source_ && kind == kind_ &&
           (ref.index < count_ || std::ranges::binary_search(ids_, ref.index));
}

bool validate(const Attachment &a, const ShapeSource &source) {
    const auto &s = a.space;
    require(s == source.space && s.kind <= SpaceKind::physical && (!s.calibration || s.view));
    const auto &g = a.geometry;
    const auto *r = std::get_if<Region>(&g);
    const bool spatial = std::holds_alternative<geo::Cuboid>(g) ||
                         std::holds_alternative<geo::Pose>(g) ||
                         std::holds_alternative<Joints3>(g) ||
                         std::holds_alternative<Selection>(g) || (r && r->kind == MaskKind::volume);
    require(spatial == (s.kind == SpaceKind::physical) && spatial == s.frame.has_value());
    if (s.frame) {
        (void)geo::Pose(*s.frame, *s.frame);
    }
    if (auto p = std::get_if<Joints2>(&g)) {
        joints(*p, source.skeleton);
    }
    if (auto p = std::get_if<Joints3>(&g)) {
        joints(*p, source.skeleton);
    }
    if (auto c = std::get_if<geo::Cuboid>(&g)) {
        (void)geo::volume(*c);
    }
    if (auto p = std::get_if<geo::Pose>(&g)) {
        require(p->target() == *s.frame);
    }
    if (auto selection = std::get_if<Selection>(&g)) {
        require(s.view && source.elements && !selection->ids.empty() && ordered(selection->ids));
        for (auto id : selection->ids) {
            require(source.elements->contains({*s.view, id}, selection->kind));
        }
    }
    if (r) {
        region_contract(*r);
        require(source.extent && *source.extent == r->cells.shape());
        require(s.kind != SpaceKind::centers && (r->kind != MaskKind::depth || s.view));
        return true;
    }
    if (spatial) {
        return true;
    }
    auto b = bounds(g);
    require(b.has_value());
    if (!source.extent) {
        return true;
    }
    auto size = *source.extent;
    require(size.width && size.height && size.depth == 1);
    const auto offset = s.kind == SpaceKind::centers ? 0.5 : 0.;
    return b->x1 >= -offset && b->y1 >= -offset && b->x2 <= size.width - offset &&
           b->y2 <= size.height - offset;
}

void validate_layer(std::span<const Attachment> items, std::size_t max_runs,
                    const std::stop_token &stop) {
    std::vector<ShapeId> ids;
    std::vector<std::uint64_t> segments;
    std::vector<mask::Run> runs;
    std::optional<mask::Shape> extent;
    ids.reserve(items.size());
    for (const auto &a : items) {
        mask::checkpoint(stop);
        require(a.space == items.front().space);
        ids.push_back(a.id);
        const auto *r = std::get_if<Region>(&a.geometry);
        if (!r) {
            continue;
        }
        region_contract(*r);
        if (!extent) {
            extent = r->cells.shape();
        }
        require(*extent == r->cells.shape());
        if (!r->segment) {
            continue;
        }
        segments.push_back(*r->segment);
        auto spans = r->cells.spans();
        if (spans.size() > max_runs - runs.size()) {
            throw std::length_error("Panoptic run limit exceeded");
        }
        runs.insert(runs.end(), spans.begin(), spans.end());
    }
    std::ranges::sort(ids);
    std::ranges::sort(segments);
    require(std::ranges::adjacent_find(ids) == ids.end() &&
            std::ranges::adjacent_find(segments) == segments.end());
    std::ranges::sort(runs, {}, [](mask::Run r) { return std::tuple(r.z, r.y, r.x0); });
    for (std::size_t i = 1; i < runs.size(); ++i) {
        const auto &a = runs[i - 1], &b = runs[i];
        require(a.z != b.z || a.y != b.y || a.x1 <= b.x0);
    }
    mask::checkpoint(stop);
}

std::vector<std::uint64_t> lost(std::span<const std::uint64_t> selected,
                                std::span<const std::uint64_t> preserved, std::size_t limit) {
    require(ordered(selected) && ordered(preserved));
    std::vector<std::uint64_t> out;
    auto it = preserved.begin();
    for (auto id : selected) {
        while (it != preserved.end() && *it < id) {
            ++it;
        }
        if (it == preserved.end() || *it != id) {
            if (out.size() == limit) {
                throw std::length_error("Lost element limit exceeded");
            }
            out.push_back(id);
        }
    }
    return out;
}

} // namespace didpix::ann
