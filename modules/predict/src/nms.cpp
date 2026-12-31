#include <didpix/predict/nms.hpp>
#include "nms_grid.hpp"
#include <didpix/geo/polys.hpp>
#include <didpix/geo/boxes.hpp>

#include <algorithm>
#include <stdexcept>
#include <numeric>
#include <cmath>
#include <set>

namespace didpix::predict {
namespace {
struct Overlap {
    double iou, cover;
};

Overlap compare(const Region &a, const Region &b, double left, double right) {
    if (a.outline.empty() && b.outline.empty()) {
        // Equal validated rectangles have unit IoU and containment.
        // Equal polygon envelopes alone would not establish this.
        if (a.bounds == b.bounds) {
            return {1, 1};
        }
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

// A strictly increasing complement preserves confidence ties in source order.
std::vector<size_t> indices(size_t count, std::span<const size_t> excluded) {
    if (excluded.size() > count) {
        throw std::invalid_argument("Invalid exclusion count");
    }
    std::vector<size_t> order(count - excluded.size());
    if (excluded.empty()) {
        std::iota(order.begin(), order.end(), size_t{0});
        return order;
    }
    // Validate before writing the compact output. Malformed skips could
    // otherwise leave more source indices than fit the requested capacity.
    if (excluded.back() >= count ||
        std::ranges::adjacent_find(excluded, std::greater_equal{}) != excluded.end()) {
        throw std::invalid_argument("Invalid exclusion index");
    }
    size_t next = 0;
    auto dest = order.begin();
    for (auto end : excluded) {
        while (next < end) {
            *dest++ = next++;
        }
        ++next;
    }
    std::iota(dest, order.end(), next);
    return order;
}

double checked_area(const Region &r, const pipe::Origin &origin) {
    if (r.origin != origin) {
        throw std::invalid_argument("Mixed source revisions");
    }
    (void)probability(r.score.value, Activation::probability);
    const auto area = geo::measure(r.bounds).area;
    if (r.outline.empty()) {
        return area;
    }
    const auto m = geo::measure(r.outline);
    if (m.bounds != r.bounds) {
        throw std::invalid_argument("Incorrect outline bounds");
    }
    return m.area;
}

std::vector<double> prepare(std::span<const Region> regions, std::span<size_t> order,
                            const std::stop_token &stop) {
    std::vector<double> areas;
    if (order.empty()) {
        return areas;
    }
    const auto origin = regions[order.front()].origin;
    if (order.size() == regions.size()) {
        areas.reserve(regions.size());
        for (const auto &row : regions) {
            if (stop.stop_requested()) {
                throw std::runtime_error("Suppression cancelled");
            }
            areas.push_back(checked_area(row, origin));
        }
    } else {
        areas.resize(order.back() + 1);
        for (auto i : order) {
            if (stop.stop_requested()) {
                throw std::runtime_error("Suppression cancelled");
            }
            areas[i] = checked_area(regions[i], origin);
        }
    }
    auto higher = [&](size_t i, size_t j) {
        const double a = regions[i].score.value, b = regions[j].score.value;
        return a == b ? i < j : a > b;
    };
    // Many detector backends already produce descending scores.
    if (!std::is_sorted(order.begin(), order.end(), higher)) {
        std::sort(order.begin(), order.end(), higher);
    }
    return areas;
}

} // namespace

Selection nms(std::span<const Region> regions, Suppression policy, std::stop_token stop) {
    return nms_except(regions, {}, policy, stop);
}

Selection nms_except(std::span<const Region> regions, std::span<const size_t> excluded,
                     Suppression policy, std::stop_token stop) {
    (void)probability(policy.iou, Activation::probability);
    if (policy.seam_cover) {
        (void)probability(*policy.seam_cover, Activation::probability);
    }
    if (regions.size() > policy.max_candidates) {
        throw std::length_error("Candidate limit");
    }
    if (stop.stop_requested() && !regions.empty()) {
        throw std::runtime_error("Suppression cancelled");
    }
    auto order = indices(regions.size(), excluded);
    const auto areas = prepare(regions, order, stop);
    Selection out;
    std::optional<detail::SurvivorGrid> grid;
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
        if (!grid && out.kept.size() == detail::SurvivorGrid::threshold &&
            order.size() >= 2 * detail::SurvivorGrid::threshold) {
            grid.emplace(regions, order, policy.max_kept);
            for (size_t rank = 0; rank < out.kept.size(); ++rank) {
                grid->insert(regions[out.kept[rank]].bounds, rank);
            }
        }
        auto suppresses = [&](size_t j) {
            const auto &b = regions[j];
            if ((!policy.class_agnostic && a.score.label != b.score.label) ||
                (policy.seams_only && a.tile == b.tile) || a.bounds.x2 <= b.bounds.x1 ||
                a.bounds.x1 >= b.bounds.x2 || a.bounds.y2 <= b.bounds.y1 ||
                a.bounds.y1 >= b.bounds.y2) {
                return false;
            }
            const auto o = compare(a, b, areas[i], areas[j]);
            if (o.iou > policy.iou ||
                (a.tile != b.tile && policy.seam_cover && o.cover > *policy.seam_cover)) {
                out.suppressed.push_back({j, i, o.iou});
                return true;
            }
            return false;
        };
        const bool suppressed = grid ? grid->any(a.bounds, out.kept, suppresses)
                                     : std::ranges::any_of(out.kept, suppresses);
        if (!suppressed) {
            if (grid) {
                grid->insert(a.bounds, out.kept.size());
            }
            out.kept.push_back(i);
        }
    }
    return out;
}

std::vector<Region> voted_boxes(std::span<const Region> regions, const Selection &selection,
                                double min_iou, std::stop_token stop) {
    (void)probability(min_iou, Activation::probability);
    const auto count = selection.kept.size();
    if (count > regions.size() || selection.suppressed.size() > regions.size() - count) {
        throw std::invalid_argument("Invalid voting population");
    }
    // A row is either unvisited, a winner's output index or already consumed.
    // No all-pairs pass or per-winner list is needed after suppression.
    std::vector<size_t> index(regions.size(), count);
    std::vector<double> weight;
    std::vector<Region> result;
    result.reserve(count);
    weight.reserve(count);
    auto consume = [&](size_t i, size_t status) -> const Region & {
        if (stop.stop_requested()) {
            throw std::runtime_error("Box voting cancelled");
        }
        if (i >= regions.size() || index[i] != count || !regions[i].outline.empty()) {
            throw std::invalid_argument("Invalid or repeated voting box");
        }
        const auto &r = regions[i];
        (void)checked_area(r, result.empty() ? r.origin : result.front().origin);
        index[i] = status;
        return r;
    };
    for (auto i : selection.kept) {
        const auto &r = consume(i, result.size());
        result.push_back(r);
        weight.push_back(r.score.value);
    }
    for (const auto &m : selection.suppressed) {
        if (m.kept >= regions.size() || index[m.kept] >= count) {
            throw std::invalid_argument("Missing voting winner");
        }
        const auto &r = consume(m.removed, count + 1);
        const auto k = index[m.kept];
        if (probability(m.iou, Activation::probability) < min_iou ||
            r.score.label != result[k].score.label || r.score.value == 0) {
            continue;
        }
        weight[k] += r.score.value;
        const double t = r.score.value / weight[k];
        auto &a = result[k].bounds;
        const auto &b = r.bounds;
        a = {std::lerp(a.x1, b.x1, t), std::lerp(a.y1, b.y1, t), std::lerp(a.x2, b.x2, t),
             std::lerp(a.y2, b.y2, t)};
        if (a.x1 >= a.x2 || a.y1 >= a.y2) {
            throw std::range_error("Collapsed voting box");
        }
    }
    return result;
}

Filtered retune(const Classes &classes, std::span<const Region> rows, const Cutoffs &policy,
                std::stop_token stop) {
    if (rows.size() > policy.nms.max_candidates) {
        throw std::length_error("Candidate limit");
    }
    if (policy.confidence) {
        (void)predict::probability(*policy.confidence, predict::Activation::probability);
    }
    std::vector<double> floors;
    floors.reserve(classes.channels().size());
    std::set<ann::ClassId> mapped;
    for (const auto &channel : classes.channels()) {
        auto threshold = policy.confidence.value_or(channel.threshold);
        if (channel.label) {
            if (auto it = policy.classes.find(*channel.label); it != policy.classes.end()) {
                threshold = predict::probability(it->second, predict::Activation::probability);
                mapped.insert(*channel.label);
            }
            if (threshold < channel.threshold) {
                throw std::invalid_argument("Cutoff below recorded floor requires new decoding");
            }
        }
        floors.push_back(threshold);
    }
    if (mapped.size() != policy.classes.size()) {
        throw std::invalid_argument("Unmapped threshold class");
    }
    Filtered result;

    for (size_t i = 0; i < rows.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Tuning cancelled");
        }
        const auto &s = rows[i].score;
        auto mapped_score = classes.resolve(s.channel, s.value);
        if (!mapped_score || mapped_score->label != s.label ||
            rows[i].origin != rows.front().origin) {
            throw std::invalid_argument("Incompatible detection evidence");
        }
        if (s.value < floors.at(s.channel)) {
            result.below.push_back(i);
        }
    }
    result.selection = predict::nms_except(rows, result.below, policy.nms, stop);
    return result;
}
} // namespace didpix::predict
