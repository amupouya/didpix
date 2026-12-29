#include <didpix/apps/splitter/balance.hpp>
#include <algorithm>
#include <numeric>
#include <cmath>

namespace didpix::apps::splitter {

namespace {
using Id = data::Id;
constexpr size_t unset = SIZE_MAX;

template <class T, class U, class Projection>
size_t index(std::span<const T> rows, U key, Projection projection) {
    auto it = std::ranges::lower_bound(rows, key, {}, projection);
    if (it == rows.end() || (*it).*projection != key) {
        throw std::invalid_argument("Unknown balance reference");
    }
    return size_t(it - rows.begin());
}
} // namespace

Balance::Balance(const Initial &initial, std::span<const Target> shares,
                 std::span<const data::Support> support, std::span<const data::Quota> quotas,
                 data::Limits limits) {
    const auto &units = initial.check.report().units;
    limits.check(units.size());
    limits.check(shares.size());
    limits.check(support.size());
    limits.check(quotas.size());
    if (shares.empty() || !std::ranges::is_sorted(shares, {}, &Target::partition) ||
        std::ranges::adjacent_find(shares, {}, &Target::partition) != shares.end()) {
        throw std::invalid_argument("Expected ordered partition targets");
    }
    size_t bytes = 0;
    limits.charge(bytes, units.size() + 1, 2 * sizeof(size_t));
    limits.charge(bytes, support.size(), sizeof(Item) + sizeof(Id));
    limits.charge(bytes, quotas.size(), sizeof(Id));
    limits.charge(bytes, shares.size(), sizeof(double));
    for (auto &share : shares) {
        if (!std::isfinite(share.ratio) || share.ratio < 0 || share.ratio > 1) {
            throw std::invalid_argument("Invalid class share");
        }
        ratios_.push_back(share.ratio);
    }
    std::vector<Id> labels;
    labels.reserve(support.size() + quotas.size());
    for (auto s : support) {
        labels.push_back(s.label);
    }
    for (auto q : quotas) {
        labels.push_back(q.label);
    }
    std::ranges::sort(labels);
    labels.erase(std::ranges::unique(labels).begin(), labels.end());
    auto column = [&](Id label) {
        return size_t(std::ranges::lower_bound(labels, label) - labels.begin());
    };

    limits.charge(bytes, labels.size(), sizeof(Id));
    size_t stride = 0;
    limits.charge(stride, shares.size(), sizeof(Cell));
    limits.charge(bytes, labels.size(), stride);
    cells_.resize(labels.size() * shares.size());
    totals_.resize(labels.size());
    placed_.assign(units.size(), unset);
    first_.resize(units.size() + 1);
    items_.reserve(support.size());
    for (auto s : support) {
        limits.check();
        auto row = index(std::span(initial.rows), s.member, &data::Assignment::member);
        if (initial.rows[row].excluded || !s.count) {
            continue;
        }
        auto leader = initial.check.components().leader(s.member);
        auto u = index(std::span(units), leader, &data::Destination::leader);
        auto label = column(s.label);
        if (s.count > UINT64_MAX - totals_[label]) {
            throw std::overflow_error("Class support sum");
        }
        totals_[label] += s.count;
        items_.push_back({u, label, s.count});
    }
    // A group may carry several rows of the same class. Apply its quota
    // and marginal gain once, using the whole indivisible contribution.
    auto key = [](Item entry) { return std::pair(entry.unit, entry.label); };
    std::ranges::sort(items_, {}, key);
    size_t count = 0;
    for (auto item : items_) {
        if (count && key(items_[count - 1]) == key(item)) {
            items_[count - 1].count += item.count;
        } else {
            items_[count++] = item;
            ++first_[item.unit + 1];
        }
    }
    items_.resize(count);
    std::partial_sum(first_.begin(), first_.end(), first_.begin());
    for (auto q : quotas) {
        limits.check();
        auto p = index(shares, q.partition, &Target::partition);
        auto &cell = cells_[column(q.label) * shares.size() + p];
        if (q.minimum > q.maximum) {
            throw std::invalid_argument("Invalid quota");
        }
        if (!cell.min && q.minimum) {
            ++missing_;
        }
        cell.min = std::max(cell.min, q.minimum);
        cell.max = std::min(cell.max, q.maximum);
    }

    // Subtract from the available total instead of summing possibly
    // unbounded maxima. Only a proven contradiction stops the search.
    for (size_t label = 0; label < labels.size(); ++label) {
        limits.check();
        Id remaining = totals_[label], uncovered = totals_[label];
        for (size_t p = 0; p < shares.size(); ++p) {
            const auto &cell = cells_[label * shares.size() + p];
            if (cell.min > cell.max || cell.min > remaining) {
                impossible_ = labels[label];
                return;
            }
            remaining -= cell.min;
            uncovered -= std::min(uncovered, cell.max);
        }
        if (uncovered) {
            impossible_ = labels[label];
            return;
        }
    }
}

std::span<const Balance::Item> Balance::entries(size_t unit) const {
    if (unit >= placed_.size()) {
        throw std::out_of_range("Unknown unit");
    }
    return std::span(items_).subspan(first_[unit], first_[unit + 1] - first_[unit]);
}

Id Balance::rarity(size_t unit) const {
    Id result = UINT64_MAX;
    for (auto entry : entries(unit)) {
        result = std::min(result, totals_[entry.label]);
    }
    return result;
}

std::optional<Gain> Balance::gain(size_t unit, size_t p) const {
    if (placed_.at(unit) != unset) {
        throw std::logic_error("Unit already placed");
    }
    auto ratio = ratios_.at(p);
    Gain score;
    for (auto item : entries(unit)) {
        const auto &cell = cells_[item.label * ratios_.size() + p];
        if (item.count > cell.max - cell.count) {
            return {};
        }
        if (cell.count < cell.min) {
            score.quota += double(std::min(item.count, cell.min - cell.count));
        }
        double total = double(totals_[item.label]);
        double delta = double(item.count) / total;
        score.balance += delta * (2 * (ratio - double(cell.count) / total) - delta);
    }
    return score;
}

void Balance::update(size_t unit, size_t p, bool add) {
    for (auto item : entries(unit)) {
        auto &cell = cells_[item.label * ratios_.size() + p];
        bool before = cell.count >= cell.min;
        cell.count = add ? cell.count + item.count : cell.count - item.count;
        if (before && cell.count < cell.min) {
            ++missing_;
        }
        if (!before && cell.count >= cell.min) {
            --missing_;
        }
    }
    placed_[unit] = add ? p : unset;
}

void Balance::place(size_t unit, size_t p) {
    if (!gain(unit, p)) {
        throw std::invalid_argument("Class quota exceeded");
    }
    update(unit, p, true);
}

void Balance::undo(size_t unit) {
    auto p = placed_.at(unit);
    if (p == unset) {
        throw std::logic_error("Unit not placed");
    }
    update(unit, p, false);
}
} // namespace didpix::apps::splitter
