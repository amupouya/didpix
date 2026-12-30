#pragma once
#include <didpix/predict/map.hpp>
#include <algorithm>
#include <array>
#include <cmath>

namespace didpix::predict::detail {
// Every possible witness must be visited in confidence order, even when
// several survivors overlap the same candidate. Each list stores ranks
// into the append-only kept sequence, never references into its storage.
class SurvivorGrid {
    using List = std::vector<size_t>;

    struct CellRange {
        size_t left, right, top, bottom;

        bool wide() const { return right - left > 1 || bottom - top > 1; }
    };

public:
    // Avoid allocating an index when the initial detections collapse into
    // a few survivors. The grid grows with the maximum useful output.
    static constexpr size_t threshold = 64;

    SurvivorGrid(std::span<const Region> regions, std::span<const size_t> order, size_t cap) {
        bounds_ = regions[order.front()].bounds;
        for (auto i : order) {
            const auto &b = regions[i].bounds;
            bounds_.x1 = std::min(bounds_.x1, b.x1);
            bounds_.x2 = std::max(bounds_.x2, b.x2);
            bounds_.y1 = std::min(bounds_.y1, b.y1);
            bounds_.y2 = std::max(bounds_.y2, b.y2);
        }
        const auto w = bounds_.x2 - bounds_.x1, h = bounds_.y2 - bounds_.y1;
        if (std::isfinite(w) && std::isfinite(h)) {
            // Match the source aspect ratio. A square grid on a long
            // strip would route most of its boxes into the overflow list.
            const auto budget =
                static_cast<double>(std::min({cap, order.size(), size_t{32768}}) / 2);
            const auto bins = [budget](double ratio) {
                return static_cast<size_t>(std::clamp(std::sqrt(budget * ratio), 1., budget));
            };
            columns_ = bins(w / h);
            rows_ = bins(h / w);
            cells_.resize(columns_ * rows_);
        }
    }

    void insert(geo::XYXY box, size_t rank) {
        if (cells_.empty()) {
            return;
        }
        const auto r = range(box);
        if (r.wide()) {
            large_.push_back(rank);
            return;
        }
        for (size_t y = r.top; y <= r.bottom; ++y) {
            for (size_t x = r.left; x <= r.right; ++x) {
                cells_[y * columns_ + x].push_back(rank);
            }
        }
    }

    template <class Match>
    bool any(geo::XYXY box, std::span<const size_t> kept, Match match) const {
        if (cells_.empty()) {
            return std::ranges::any_of(kept, match);
        }
        const auto r = range(box);
        if (r.wide()) {
            return std::ranges::any_of(kept, match);
        }
        std::array<std::span<const size_t>, 5> lists;
        size_t count = 0;
        auto add = [&](const List &list) {
            if (!list.empty()) {
                lists[count++] = list;
            }
        };
        add(large_);
        for (size_t y = r.top; y <= r.bottom; ++y) {
            for (size_t x = r.left; x <= r.right; ++x) {
                add(cells_[y * columns_ + x]);
            }
        }
        // Merge at most four cells and the overflow list without a sort
        // or per-query allocation. Consume a shared rank only once.
        while (count) {
            size_t rank = lists[0].front();
            for (size_t i = 1; i < count; ++i) {
                rank = std::min(rank, lists[i].front());
            }
            if (match(kept[rank])) {
                return true;
            }
            for (size_t i = count; i-- > 0;) {
                if (lists[i].front() == rank) {
                    lists[i] = lists[i].subspan(1);
                    if (lists[i].empty()) {
                        lists[i] = lists[--count];
                    }
                }
            }
        }
        return false;
    }

private:
    CellRange range(geo::XYXY box) const {
        auto cell = [](double value, double low, double high, size_t count) {
            const double fraction = (value - low) / (high - low);
            return std::min(count - 1, static_cast<size_t>(fraction * static_cast<double>(count)));
        };
        return {cell(box.x1, bounds_.x1, bounds_.x2, columns_),
                cell(box.x2, bounds_.x1, bounds_.x2, columns_),
                cell(box.y1, bounds_.y1, bounds_.y2, rows_),
                cell(box.y2, bounds_.y1, bounds_.y2, rows_)};
    }

    geo::XYXY bounds_{};
    size_t columns_{}, rows_{};
    std::vector<List> cells_;
    List large_;
};

} // namespace didpix::predict::detail
