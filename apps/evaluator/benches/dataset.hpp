#pragma once

#include <didpix/apps/evaluator/detect.hpp>

namespace didpix::apps::evaluator::fixture {
/// A single persistent track with one exact match per frame.
struct Dataset {
    std::vector<Source> frames;
    Predictions predictions{{2, 1}, {}, {}};
    Labels labels{{3, 1}, {}, {}};

    explicit Dataset(unsigned count) {
        for (unsigned i = 1; i <= count; ++i) {
            data::Ref ref{{1, i}, 1};
            frames.push_back({ref, 1, 1});
            Object box{ref, 1, 7, geo::XYXY{0, 0, 2, 2}, 4};
            predictions.coverage.push_back(ref);
            predictions.rows.push_back({box, .8});
            labels.coverage.push_back(ref);
            labels.rows.push_back({box});
        }
    }

    Evidence evidence(eval::Split split = eval::Split::test) const {
        return {Roster({1, 1}, split, frames), {{4, 1}, {7}}, predictions, labels};
    }
};
} // namespace didpix::apps::evaluator::fixture
