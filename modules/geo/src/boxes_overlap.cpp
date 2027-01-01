#include "boxes_ops.hpp"
#include <didpix/buf/size.hpp>
#include <didpix/geo/box_join.hpp>
#include <algorithm>
#include <array>
#include <vector>

namespace didpix::geo {

namespace {

double area(XYXY box) {
    const double w = box.x2 - box.x1, h = box.y2 - box.y1;
    // Opposite extremes can overflow one span even for a finite area.
    // Halve that axis before subtraction and compensate on the other axis.
    if (!std::isfinite(w)) {
        return box_detail::area(box.x2 / 2 - box.x1 / 2, 2 * h);
    }
    if (!std::isfinite(h)) {
        return box_detail::area(2 * w, box.y2 / 2 - box.y1 / 2);
    }
    return box_detail::area(w, h);
}

double checked_area(XYXY box) {
    box_detail::require_valid(box);
    return area(box);
}

BoxOverlap score(XYXY a, XYXY b, double area_a, double area_b) {
    const auto c = box_detail::common_bounds(a, b);
    const double shared = box_detail::has_area(c) ? area(c) : 0;
    // Subtract the shared part before adding to avoid intermediate overflow.
    const double total = std::max(area_a, area_b) + (std::min(area_a, area_b) - shared);
    if (!std::isfinite(total)) {
        throw std::range_error("Union area is not representable");
    }
    const double iou = shared / total;
    if (shared > 0 && iou == 0) {
        throw std::range_error("Positive IoU is not representable");
    }
    return {shared, total, iou};
}

} // namespace

BoxOverlap overlap(XYXY a, XYXY b) {
    return score(a, b, checked_area(a), checked_area(b));
}

void overlap(std::span<const XYXY> a, std::span<const XYXY> b, std::span<BoxOverlap> output) {
    box_detail::check_batch(a, output);
    box_detail::check_batch(b, output);
    for (std::size_t i = 0; i < a.size(); ++i) {
        output[i] = overlap(a[i], b[i]);
    }
}

void overlap(XYXY reference, std::span<const XYXY> boxes, std::span<BoxOverlap> output) {
    box_detail::check_batch(boxes, output);
    const double ref_area = checked_area(reference);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        output[i] = score(reference, boxes[i], ref_area, checked_area(boxes[i]));
    }
}

void overlap_block(std::span<const XYXY> a, std::span<const XYXY> b, std::span<BoxOverlap> output) {
    // Check the product before multiplication so every row offset fits in size_t.
    if (output.size() != buf::mul(a.size(), b.size())) {
        throw std::invalid_argument("Output size does not match overlap block");
    }
    if (output.empty()) {
        return;
    }
    box_detail::disjoint(a, output);
    box_detail::disjoint(b, output);
    if (a.size() == 1) {
        overlap(a.front(), b, output);
        return;
    }
    // Store each column area in the final row until its last use. The
    // disjointness checks above make this safe even for overlapping inputs.
    auto columns = output.last(b.size());
    for (size_t j = 0; j < b.size(); ++j) {
        columns[j].union_area = checked_area(b[j]);
    }
    for (auto box : a) {
        const auto value = checked_area(box);
        for (size_t j = 0; j < b.size(); ++j) {
            output[j] = score(box, b[j], value, columns[j].union_area);
        }
        output = output.subspan(b.size());
    }
}

namespace {
struct Event {
    XYXY box;
    double area;
    size_t index;
    bool right;
};

void checkpoint(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Box join cancelled");
    }
}

double append(std::vector<Event> &events, std::span<const XYXY> boxes, bool right,
              std::stop_token stop) {
    double largest = 0;
    for (size_t i = 0; i < boxes.size(); ++i) {
        if (i % 4096 == 0) {
            checkpoint(stop);
        }
        const double value = checked_area(boxes[i]);
        events.push_back({boxes[i], value, i, right});
        largest = std::max(largest, value);
    }
    return largest;
}
} // namespace

void visit_overlaps(std::span<const XYXY> left, std::span<const XYXY> right,
                    const std::function<void(std::span<const ScoredPair>)> &emit,
                    std::stop_token stop) {
    checkpoint(stop);
    if (!emit) {
        throw std::invalid_argument("Missing box visitor");
    }
    if (left.empty() || right.empty()) {
        return;
    }
    std::vector<Event> events;
    events.reserve(buf::add(left.size(), right.size()));
    const auto a = append(events, left, false, stop);
    const auto b = append(events, right, true, stop);
    // Bound callback traffic even when every box intersects every other box.
    std::array<ScoredPair, 256> pairs;
    size_t used = 0;
    const auto flush = [&] {
        if (used) {
            emit(std::span(pairs).first(used));
            used = 0;
        }
        checkpoint(stop);
    };
    const auto visit = [&](const Event &first, const Event &second) {
        const double value = score(first.box, second.box, first.area, second.area).iou;
        if (value > 0) {
            pairs[used++] = {{first.index, second.index}, value};
            if (used == pairs.size()) {
                flush();
            }
        }
    };
    // A disjoint union can still overflow. Preserve the scalar error for
    // extreme coordinates. Small products also cost less than sorting.
    auto shared = events.front().box;
    for (const auto &e : events) {
        shared = box_detail::common_bounds(shared, e.box);
        if (!box_detail::has_area(shared)) {
            break;
        }
    }
    if (!std::isfinite(a + b) || std::min(left.size(), right.size()) <= 4 ||
        box_detail::has_area(shared)) {
        for (size_t i = 0; i < left.size(); ++i) {
            checkpoint(stop);
            for (size_t j = left.size(); j < events.size(); ++j) {
                visit(events[i], events[j]);
            }
        }
        flush();
        return;
    }
    // Transpose both inputs together for tall scenes. The active lists
    // then only compare boxes whose projections intersect on the sweep axis.
    const auto [xmin, xmax] =
        std::ranges::minmax_element(events, {}, [](const Event &e) { return e.box.x1; });
    const auto [ymin, ymax] =
        std::ranges::minmax_element(events, {}, [](const Event &e) { return e.box.y1; });
    if (ymax->box.y1 - ymin->box.y1 > xmax->box.x1 - xmin->box.x1) {
        for (auto &e : events) {
            std::swap(e.box.x1, e.box.y1);
            std::swap(e.box.x2, e.box.y2);
        }
    }
    std::ranges::sort(events, {}, [](const Event &e) { return e.box.x1; });
    std::array<std::vector<const Event *>, 2> active;
    for (const auto &current : events) {
        checkpoint(stop);
        auto &others = active[!current.right];
        size_t i = 0;
        while (i < others.size()) {
            const auto &prior = *others[i];
            if (prior.box.x2 <= current.box.x1) {
                others[i] = others.back();
                others.pop_back();
                continue;
            }
            ++i;
            if (prior.box.y2 <= current.box.y1 || current.box.y2 <= prior.box.y1) {
                continue;
            }
            if (current.right) {
                visit(prior, current);
            } else {
                visit(current, prior);
            }
        }
        active[current.right].push_back(&current);
    }
    flush();
}
} // namespace didpix::geo
