#include <didpix/apps/review/match.hpp>
#include <algorithm>
#include <cmath>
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

// Compact ordinals preserve object identity order across both matching passes.
// The provider can break score ties without depending on storage order.
std::vector<size_t> ordered(std::span<const Box> boxes) {
    std::vector<size_t> indices(boxes.size());
    std::iota(indices.begin(), indices.end(), 0);
    auto id = [&](size_t i) { return boxes[i].object.id; };
    std::ranges::sort(indices, {}, id);
    if (std::ranges::adjacent_find(indices, {}, id) != indices.end()) {
        throw std::invalid_argument("Repeated object identity in one pass");
    }
    return indices;
}

struct Sides {
    std::vector<eval::Prediction> input;
    std::vector<eval::Truth> expected;
};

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
    limits.charge(bytes, input.size(), 2 * sizeof(eval::Prediction));
    limits.charge(bytes, expected.size(), 2 * sizeof(eval::Truth));
    limits.charge(bytes, input.size(), sizeof(size_t));
    limits.charge(bytes, expected.size(), sizeof(size_t));
    auto left = ordered(input), right = ordered(expected);
    Sides all, residual;
    all.input.reserve(input.size());
    all.expected.reserve(expected.size());
    for (size_t i = 0; i < left.size(); ++i) {
        limits.check();
        auto &box = input[left[i]];
        validate(box);
        all.input.push_back({{sample.key.id, i}, box.label, box.confidence.value_or(1)});
    }
    for (size_t j = 0; j < right.size(); ++j) {
        limits.check();
        auto &box = expected[right[j]];
        validate(box);
        all.expected.push_back({{sample.key.id, j}, box.label});
    }
    Comparison result{sample, observed, reference, t, 0, {}};
    auto pass = [&](const Sides &sides, bool loose) {
        eval::Protocol protocol{loose ? t.associate : t.agree, 0,     sides.input.size(),
                                eval::Tie::identity,           loose, t.pairs - result.pairs};
        auto similarity = [&](size_t i, size_t j) {
            return eval::similarity(input[left[sides.input[i].key.object]].bounds,
                                    expected[right[sides.expected[j].key.object]].bounds);
        };
        auto matches = eval::match(sides.input, sides.expected, similarity, protocol, limits.stop);
        result.pairs += matches.pairs;
        for (auto &event : matches.events) {
            if (!loose && event.status == eval::Status::extra) {
                residual.input.push_back(*event.predicted);
                continue;
            }
            if (!loose && event.status == eval::Status::miss) {
                residual.expected.push_back(*event.reference);
                continue;
            }
            limits.emit(result.rows.size() + 1);
            limits.charge(bytes, 1, sizeof(Difference));
            Difference d{{}, {}, event.quality};
            if (event.predicted) {
                d.observed = input[left[event.predicted->key.object]];
            }
            if (event.reference) {
                d.reference = expected[right[event.reference->key.object]];
            }
            if (d.observed && d.reference) {
                d.category = d.observed->label != d.reference->label;
                d.geometry = *d.overlap < t.agree;
            }
            d.low_confidence =
                d.observed && d.observed->confidence && *d.observed->confidence < t.low_confidence;
            result.rows.push_back(d);
        }
    };
    pass(all, false);
    if (!residual.input.empty() || !residual.expected.empty()) {
        pass(residual, true);
    }
    return result;
}

} // namespace didpix::apps::review
