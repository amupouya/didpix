#include <didpix/apps/evaluator/confusion.hpp>

#include <algorithm>

namespace didpix::apps::evaluator {

Matrix::Matrix(Roster roster, Element element, std::vector<eval::Observation> rows, size_t preview,
               data::Limits limits)
    : roster_(std::move(roster)), element_(element) {
    if (element < Element::sample || element > Element::vertex) {
        throw std::invalid_argument("Unknown semantic element");
    }
    limits.check(rows.size());
    size_t bytes = 0;
    limits.charge(bytes, rows.size(), sizeof(Row));
    limits.charge(bytes, std::min(preview, rows.size()), sizeof(eval::Observation));
    index_.reserve(rows.size());
    for (auto &r : rows) {
        limits.check();
        (void)roster_.source(r.sample);
        index_.push_back({{r.truth, r.prediction}, {r.sample, r.element}});
    }
    // A dense point or voxel ID cannot contribute twice even across cells.
    std::ranges::sort(index_, {}, &Row::key);
    for (size_t i = 1; i < index_.size(); ++i) {
        auto a = index_[i - 1].key, b = index_[i].key;
        if (a == b || (element == Element::sample && a.sample == b.sample)) {
            throw std::invalid_argument("Duplicate semantic observation");
        }
    }
    report_ = eval::confusion(rows, preview, limits.stop);
    limits.emit(report_.cells.size());
    // Refill in place to omit ignored rows without retaining all source data.
    index_.clear();
    for (auto &r : rows) {
        if (!r.ignore) {
            index_.push_back({{r.truth, r.prediction}, {r.sample, r.element}});
        }
    }
    std::ranges::sort(index_, {}, [](const Row &r) { return std::pair{r.cell, r.key}; });
}

std::vector<Location> Matrix::page(Cell cell, size_t offset, size_t count,
                                   data::Limits limits) const {
    limits.check();
    auto range = std::ranges::equal_range(index_, cell, {}, &Row::cell);
    if (offset > range.size()) {
        throw std::out_of_range("Cell offset past end");
    }
    size_t n = std::min(count, range.size() - offset), bytes = 0;
    limits.emit(n);
    limits.charge(bytes, n, sizeof(Location));
    std::vector<Location> result;
    result.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        limits.check();
        auto key = range[offset + i].key;
        result.push_back({roster_.source(key.sample).ref, key.object});
    }
    return result;
}

} // namespace didpix::apps::evaluator
