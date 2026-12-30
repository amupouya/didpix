#include <didpix/apps/review/match.hpp>
#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>

namespace didpix::apps::review {

void validate(const Box &box) {
    auto b = box.bounds;
    if (!(b.x2 > b.x1 && b.y2 > b.y1) || !std::isfinite(b.x2 - b.x1) ||
        !std::isfinite(b.y2 - b.y1) ||
        (box.confidence && !(*box.confidence >= 0 && *box.confidence <= 1))) {
        throw std::invalid_argument("Invalid review box");
    }
}

void validate(Thresholds t) {
    if (!(t.associate > 0 && t.associate <= t.agree && t.agree <= 1) ||
        !(t.low_confidence >= 0 && t.low_confidence <= 1)) {
        throw std::invalid_argument("Invalid review thresholds");
    }
}

namespace {

// Use the original span directly unless identities are out of order.
class OrderedBoxes {
    std::span<const Box> boxes_;
    std::vector<size_t> order_;

public:
    OrderedBoxes(std::span<const Box> boxes, const data::Limits &limits, size_t &bytes)
        : boxes_(boxes) {
        for (size_t i = 1; i < boxes.size(); ++i) {
            limits.check();
            if (boxes[i - 1].object.id < boxes[i].object.id) {
                continue;
            }
            limits.charge(bytes, boxes.size(), sizeof(size_t));
            order_.resize(boxes.size());
            std::iota(order_.begin(), order_.end(), 0);
            auto id = [&](size_t j) { return boxes[j].object.id; };
            std::ranges::sort(order_, {}, id);
            if (std::ranges::adjacent_find(order_, {}, id) != order_.end()) {
                throw std::invalid_argument("Repeated object identity in one pass");
            }
            break;
        }
    }

    const Box &operator[](size_t i) const { return boxes_[order_.empty() ? i : order_[i]]; }
};

// Project onto the axis with greater spread, including vertical strips.
// Keep extreme boxes in every candidate window so that the geometry
// provider still reports unrepresentable areas and unions.
struct Projection {
    double min_x = std::numeric_limits<double>::max(), max_x = -min_x;
    double min_y = min_x, max_y = -min_y;

    void include(geo::XYXY b) {
        min_x = std::min(min_x, b.x1);
        max_x = std::max(max_x, b.x1);
        min_y = std::min(min_y, b.y1);
        max_y = std::max(max_y, b.y1);
    }

    eval::Interval operator()(geo::XYXY b) const {
        constexpr auto largest = std::numeric_limits<double>::max();
        const auto area = (b.x2 - b.x1) * (b.y2 - b.y1);
        if (area == 0 || area > largest / 2) {
            return {-largest, largest};
        }
        return max_y - min_y > max_x - min_x ? eval::Interval{b.y1, b.y2}
                                             : eval::Interval{b.x1, b.x2};
    }
};

Difference difference(const OrderedBoxes &left, const OrderedBoxes &right, const eval::Event &event,
                      Thresholds t) {
    Difference d{{}, {}, event.quality};
    if (event.predicted) {
        d.observed = left[event.predicted->key.object];
        d.low_confidence = d.observed->confidence && *d.observed->confidence < t.low_confidence;
    }
    if (event.reference) {
        d.reference = right[event.reference->key.object];
    }
    if (d.observed && d.reference) {
        d.category = d.observed->label != d.reference->label;
        d.geometry = *d.overlap < t.agree;
    }
    return d;
}

} // namespace

Comparison match(data::Ref sample, data::Version observed, std::span<const Box> input,
                 data::Version reference, std::span<const Box> expected, Thresholds t,
                 data::Limits limits) {
    validate(t);
    if (observed == reference) {
        throw std::invalid_argument("Repeated comparison pass");
    }
    limits.check(input.size());
    limits.check(expected.size());
    size_t bytes = 0;
    limits.charge(bytes, input.size(), sizeof(eval::Prediction));
    limits.charge(bytes, expected.size(), sizeof(eval::Truth));
    OrderedBoxes left(input, limits, bytes), right(expected, limits, bytes);
    std::vector<eval::Prediction> predictions;
    std::vector<eval::Truth> refs;
    predictions.reserve(input.size());
    refs.reserve(expected.size());
    for (size_t i = 0; i < input.size(); ++i) {
        limits.check();
        auto &box = left[i];
        validate(box);
        predictions.push_back({{sample.key.id, i}, box.label, box.confidence.value_or(1)});
    }
    Projection project;
    for (size_t j = 0; j < expected.size(); ++j) {
        limits.check();
        auto &box = right[j];
        validate(box);
        project.include(box.bounds);
        refs.push_back({{sample.key.id, j}, box.label});
    }

    Comparison result{sample, observed, reference, t, 0, {}};
    auto emit = [&](const eval::Event &event) {
        limits.check();
        limits.emit(result.rows.size() + 1);
        limits.charge(bytes, 1, sizeof(Difference));
        result.rows.push_back(difference(left, right, event, t));
    };
    auto pass = [&](bool loose) {
        eval::Protocol protocol{loose ? t.associate : t.agree, 0,     predictions.size(),
                                eval::Tie::identity,           loose, t.pairs - result.pairs};
        auto a = [&](size_t i) { return left[predictions[i].key.object].bounds; };
        auto b = [&](size_t j) { return right[refs[j].key.object].bounds; };
        auto similarity = [&](size_t i, size_t j) { return eval::similarity(a(i), b(j)); };
        auto matches = eval::match_intervals(
            predictions, refs, similarity, [&](size_t i) { return project(a(i)); },
            [&](size_t j) { return project(b(j)); }, protocol, limits.stop);
        result.pairs += matches.pairs;
        // Events own their evidence. Refill the same buffers with unmatched
        // objects so the second pass never holds a second copy of both sides.
        predictions.clear();
        refs.clear();
        for (const auto &event : matches.events) {
            if (!loose && event.status == eval::Status::extra) {
                predictions.push_back(*event.predicted);
            } else if (!loose && event.status == eval::Status::miss) {
                refs.push_back(*event.reference);
            } else {
                emit(event);
            }
        }
    };
    pass(false);
    if (!predictions.empty() && !refs.empty()) {
        pass(true);
    } else {
        // With only one side left, no further pairing or re-ranking is possible.
        for (auto &p : predictions) {
            emit({eval::Status::extra, p, {}, {}});
        }
        for (auto &r : refs) {
            emit({eval::Status::miss, {}, r, {}});
        }
    }
    return result;
}

} // namespace didpix::apps::review
