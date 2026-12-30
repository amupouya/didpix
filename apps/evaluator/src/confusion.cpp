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
    if (element == Element::sample && rows.size() != roster_.size()) {
        throw std::invalid_argument("Incomplete sample classification");
    }
    limits.charge(bytes, std::min(preview, rows.size()), sizeof(eval::Observation));
    // Preserve the supplied preview order before grouping source keys.
    report_ = eval::confusion(rows, preview, limits.stop);
    limits.emit(report_.cells.size());
    limits.charge(bytes, report_.cells.size(), sizeof(Cell) + sizeof(Range));
    limits.charge(bytes, report_.observed, sizeof(eval::Key));
    auto key = [](const eval::Observation &row) { return eval::Key{row.sample, row.element}; };
    if (!std::ranges::is_sorted(rows, {}, key)) {
        std::ranges::sort(rows, {}, key);
    }

    // Allocate a contiguous range for each populated cell. Store only source
    // keys per element, rather than copying the class pair for every pixel.
    size_t offset = 0;
    for (auto &[cell, count] : report_.cells) {
        ranges_.emplace(Cell{cell.first, cell.second}, Range{offset, offset});
        offset += count;
    }
    index_.resize(report_.observed);
    std::optional<eval::Key> prior;
    for (auto &row : rows) {
        limits.check();
        auto id = key(row);
        if (id.sample >= roster_.size()) {
            throw std::out_of_range("Unknown local sample");
        }
        if (prior && (*prior == id || (element == Element::sample && prior->sample == id.sample))) {
            throw std::invalid_argument("Duplicate semantic observation");
        }
        prior = id;
        if (!row.ignore) {
            auto &range = ranges_.at({row.truth, row.prediction});
            index_[range.end++] = id;
        }
    }
}

std::vector<Location> Matrix::page(Cell cell, size_t offset, size_t count,
                                   data::Limits limits) const {
    limits.check();
    auto found = ranges_.find(cell);
    auto range = found == ranges_.end() ? Range{} : found->second;
    auto length = range.end - range.begin;
    if (offset > length) {
        throw std::out_of_range("Cell offset past end");
    }
    size_t n = std::min(count, length - offset), bytes = 0;
    limits.emit(n);
    limits.charge(bytes, n, sizeof(Location));
    std::vector<Location> result;
    result.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        limits.check();
        auto key = index_[range.begin + offset + i];
        result.push_back({roster_.source(key.sample).ref, key.object});
    }
    return result;
}

} // namespace didpix::apps::evaluator
