#include <didpix/predict/map.hpp>
#include <didpix/geo/warp.hpp>

#include <stdexcept>

namespace didpix::predict {
namespace {
geo::XYXY frame(geo::Extent2 s) {
    return {0, 0, double(s.width), double(s.height)};
}

geo::Polys polygon(const geo::Quad &q) {
    return {geo::Polygon{geo::Ring(q.begin(), q.end()), {}}};
}

struct Step {
    geo::XYXY target, source;
    geo::Map2 inverse;
};

bool clip(Region &r, geo::XYXY window) {
    if (geo::contains(window, r.bounds)) {
        return true;
    }
    auto visible = geo::intersection(window, r.bounds);
    if (!visible) {
        return false;
    }
    if (r.outline.empty()) {
        r.bounds = *visible;
        return true;
    }
    r.outline = geo::clip(r.outline, window);
    if (r.outline.empty()) {
        return false;
    }
    r.bounds = *geo::measure(r.outline).bounds;
    return true;
}

void project(Region &r, const geo::Map2 &inverse) {
    if (r.outline.empty()) {
        auto mapped = geo::warp(inverse, r.bounds);
        r.bounds = mapped.envelope;
        if (!mapped.axis_aligned) {
            r.outline = polygon(mapped.vertices);
        }
    } else {
        r.outline = geo::warp(inverse, r.outline);
        r.bounds = *geo::measure(r.outline).bounds;
    }
}
} // namespace

std::vector<Region> restore(const pipe::Path &path, uint64_t tile,
                            std::span<const Detection> predictions, std::stop_token stop) {
    std::vector<Step> back;
    for (auto it = path.steps().rbegin(); it != path.steps().rend(); ++it) {
        const auto &p = it->placement;
        back.push_back({p.target.value_or(frame(p.output)), p.source.value_or(frame(p.input)),
                        geo::inverse(p.map)});
    }
    std::vector<Region> result;
    result.reserve(predictions.size());
    for (const auto &d : predictions) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Mapping cancelled");
        }
        Region r{path.origin(), tile, d.row, d.score, {}};
        if (auto box = std::get_if<geo::XYXY>(&d.box)) {
            r.bounds = *box;
        } else {
            auto obb = std::get<geo::OBB>(d.box);
            r.bounds = geo::bounds(obb);
            r.outline = polygon(geo::corners(obb));
        }
        if (!clip(r, frame(path.output()))) {
            continue;
        }
        bool visible = true;
        for (const auto &step : back) {
            if (!clip(r, step.target)) {
                visible = false;
                break;
            }
            project(r, step.inverse);
            if (!clip(r, step.source)) {
                visible = false;
                break;
            }
        }
        if (visible) {
            result.push_back(std::move(r));
        }
    }
    return result;
}
} // namespace didpix::predict
