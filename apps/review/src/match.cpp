#include <didpix/apps/review/match.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::review {

namespace {
void validate(const Box &box) {
    auto b = box.bounds;
    if (!(b.x2 > b.x1 && b.y2 > b.y1) || !std::isfinite(b.x2 - b.x1) ||
        !std::isfinite(b.y2 - b.y1) ||
        (box.confidence && !(*box.confidence >= 0 && *box.confidence <= 1))) {
        throw std::invalid_argument("Invalid review box");
    }
}

struct Sides {
    std::vector<eval::Prediction> input;
    std::vector<eval::Truth> expected;
};
} // namespace

Comparison match(data::Ref sample, data::Version observed, std::span<const Box> input,
                 data::Version reference, std::span<const Box> expected, Thresholds t,
                 data::Limits limits) {
    if (observed == reference || !(t.associate > 0 && t.associate <= t.agree && t.agree <= 1) ||
        !(t.low_confidence >= 0 && t.low_confidence <= 1)) {
        throw std::invalid_argument("Invalid comparison passes or thresholds");
    }
    limits.check(input.size());
    limits.check(expected.size());
    size_t bytes = 0;
    limits.charge(bytes, input.size(), 2 * sizeof(eval::Prediction));
    limits.charge(bytes, expected.size(), 2 * sizeof(eval::Truth));
    Sides all, residual;
    auto prepare = [&](auto boxes, auto &rows) {
        rows.reserve(boxes.size());
        for (size_t i = 0; i < boxes.size(); ++i) {
            limits.check();
            validate(boxes[i]);
            rows.push_back({{sample.key.id, i}, boxes[i].label});
        }
    };
    prepare(input, all.input);
    prepare(expected, all.expected);
    for (size_t i = 0; i < input.size(); ++i) {
        all.input[i].score = input[i].confidence.value_or(1);
    }
    Comparison result{sample, observed, reference, t, 0, {}};
    auto pass = [&](const Sides &sides, bool loose) {
        eval::Protocol protocol{loose ? t.associate : t.agree, 0,     sides.input.size(),
                                eval::Tie::identity,           loose, t.pairs - result.pairs};
        auto similarity = [&](size_t i, size_t j) {
            return eval::similarity(input[sides.input[i].key.object].bounds,
                                    expected[sides.expected[j].key.object].bounds);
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
                d.observed = input[event.predicted->key.object];
            }
            if (event.reference) {
                d.reference = expected[event.reference->key.object];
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
