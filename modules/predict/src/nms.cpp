#include <didpix/predict/nms.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/geo/boxes.hpp>

#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace didpix::predict {
namespace {
struct Overlap {
    double iou, cover;
};

Overlap compare(const Region &a, const Region &b, double left, double right) {
    if (a.outline.empty() && b.outline.empty()) {
        auto o = geo::overlap(a.bounds, b.bounds);
        return {o.iou, o.intersection_area / std::min(left, right)};
    }
    double common;
    if (a.outline.empty()) {
        common = geo::area(geo::clip(b.outline, a.bounds));
    } else if (b.outline.empty()) {
        common = geo::area(geo::clip(a.outline, b.bounds));
    } else {
        common = geo::overlap(a.outline, b.outline).intersection_area;
    }
    return {common / (left + right - common), common / std::min(left, right)};
}
} // namespace

Selection nms(std::span<const Region> regions, Suppression policy, std::stop_token stop) {
    (void)probability(policy.iou, Activation::probability);
    if (policy.seam_cover) {
        (void)probability(*policy.seam_cover, Activation::probability);
    }
    if (regions.size() > policy.max_candidates) {
        throw std::length_error("Candidate limit");
    }
    std::vector<size_t> order(regions.size());
    std::iota(order.begin(), order.end(), 0);
    std::vector<double> areas;
    areas.reserve(order.size());
    for (const auto &r : regions) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Suppression cancelled");
        }
        if (r.origin != regions.front().origin) {
            throw std::invalid_argument("Mixed source revisions");
        }
        (void)probability(r.score.value, Activation::probability);
        auto area = geo::measure(r.bounds).area;
        if (!r.outline.empty()) {
            auto m = geo::measure(r.outline);
            if (m.bounds != r.bounds) {
                throw std::invalid_argument("Incorrect outline bounds");
            }
            area = m.area;
        }
        areas.push_back(area);
    }
    std::sort(order.begin(), order.end(), [&](size_t i, size_t j) {
        double a = regions[i].score.value, b = regions[j].score.value;
        return a == b ? i < j : a > b;
    });
    Selection out;
    // Compare with survivors only. The output cap bounds work per candidate.
    // Disjoint bounds cannot intersect, even for rotated or clipped shapes.
    for (auto i : order) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Suppression cancelled");
        }
        if (out.kept.size() == policy.max_kept) {
            out.limited.push_back(i);
            continue;
        }
        const auto &a = regions[i];
        bool keep = true;
        for (auto j : out.kept) {
            const auto &b = regions[j];
            if ((!policy.class_agnostic && a.score.label != b.score.label) ||
                (policy.seams_only && a.tile == b.tile)) {
                continue;
            }
            if (a.bounds.x2 <= b.bounds.x1 || a.bounds.x1 >= b.bounds.x2 ||
                a.bounds.y2 <= b.bounds.y1 || a.bounds.y1 >= b.bounds.y2) {
                continue;
            }
            auto o = compare(a, b, areas[i], areas[j]);
            if (o.iou > policy.iou ||
                (a.tile != b.tile && policy.seam_cover && o.cover > *policy.seam_cover)) {
                out.suppressed.push_back({j, i, o.iou});
                keep = false;
                break;
            }
        }
        if (keep) {
            out.kept.push_back(i);
        }
    }
    return out;
}
} // namespace didpix::predict
