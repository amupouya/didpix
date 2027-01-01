#include <didpix/geo/box_join.hpp>
#include <didpix/predict/track.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::predict {
namespace {
struct Best {
    size_t index = 0;
    double score = 0;
    bool unique = false;

    void consider(size_t i, double value) {
        if (value > score) {
            index = i;
            score = value;
            unique = true;
        } else if (value == score) {
            unique = false;
        }
    }
};

void checkpoint(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Tracking cancelled");
    }
}

// Only mutual unique maxima survive. Ties are independent of visitation order.
void associate(std::span<const geo::XYXY> previous, std::span<const uint64_t> ids,
               std::span<const geo::XYXY> boxes, double threshold, std::span<uint64_t> result,
               std::stop_token stop) {
    std::vector<Best> rows(previous.size()), columns(boxes.size());
    geo::visit_overlaps(
        previous, boxes,
        [&](std::span<const geo::ScoredPair> batch) {
            for (const auto &[pair, iou] : batch) {
                if (iou >= threshold) {
                    rows[pair.first].consider(pair.second, iou);
                    columns[pair.second].consider(pair.first, iou);
                }
            }
        },
        stop);
    for (size_t j = 0; j < columns.size(); ++j) {
        auto best = columns[j];
        if (best.unique && rows[best.index].unique && rows[best.index].index == j) {
            result[j] = ids[best.index];
        }
    }
}
} // namespace

Tracker::Tracker(double min_iou, size_t max_boxes) : min_iou_(min_iou), max_boxes_(max_boxes) {
    if (!(min_iou > 0 && min_iou <= 1) || !max_boxes) {
        throw std::invalid_argument("Invalid tracking limits");
    }
}

void Tracker::cut() noexcept {
    previous_.clear();
    ids_.clear();
    frame_.reset();
}

std::vector<uint64_t> Tracker::update(uint64_t frame, std::span<const geo::XYXY> boxes,
                                      std::stop_token stop) {
    checkpoint(stop);
    if (frame_ && frame <= *frame_) {
        throw std::invalid_argument("Out-of-order tracking frame");
    }
    if (boxes.size() > max_boxes_) {
        throw std::length_error("Too many boxes for tracking");
    }
    std::vector<uint64_t> result(boxes.size());
    if (!previous_.empty() && !boxes.empty() && frame - *frame_ == 1) {
        associate(previous_, ids_, boxes, min_iou_, result, stop);
    } else {
        std::vector<geo::BoxCheck> checks(boxes.size());
        geo::validate(boxes, checks);
        if (std::ranges::any_of(checks,
                                [](const auto &row) { return row.issue != geo::BoxIssue::none; })) {
            throw std::invalid_argument("Invalid tracking box");
        }
    }
    auto last = last_id_;
    for (auto &id : result) {
        if (!id) {
            if (last == UINT64_MAX) {
                throw std::overflow_error("Track IDs exhausted");
            }
            id = ++last;
        }
    }
    checkpoint(stop);
    // Finish both allocations before replacing either side of the previous correspondence.
    previous_.reserve(boxes.size());
    ids_.reserve(boxes.size());
    previous_.assign(boxes.begin(), boxes.end());
    ids_.assign(result.begin(), result.end());
    frame_ = frame;
    last_id_ = last;
    return result;
}
} // namespace didpix::predict
