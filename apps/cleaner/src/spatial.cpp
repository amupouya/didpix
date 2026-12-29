#include <didpix/apps/cleaner/spatial.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <tuple>

namespace didpix::apps::cleaner {

namespace {

using Cell = std::array<std::int64_t, 3>;

struct Row {
    Cell cell;
    size_t index;
};

std::int64_t bin(double value, double radius) {
    double cell = std::floor(value / radius);
    if (std::abs(cell) >= 0x1p52) {
        throw std::out_of_range("Point exceeds cell precision");
    }
    return static_cast<std::int64_t>(cell);
}

// Each possible neighbor lies in one of 27 cells. Stop as soon as the
// minimum support is proven, even inside a densely populated cell.
bool supported(const Row &row, std::span<const Row> rows, std::span<const scene::Point> input,
               double radius, size_t required, size_t &remaining) {
    auto p = input[row.index].position;
    auto [x, y, z] = row.cell;
    for (auto i = x - 1; i <= x + 1; ++i) {
        for (auto j = y - 1; j <= y + 1; ++j) {
            auto first = std::ranges::lower_bound(rows, Cell{i, j, z - 1}, {}, &Row::cell);
            for (auto it = first; it != rows.end() && it->cell <= Cell{i, j, z + 1}; ++it) {
                if (it->index == row.index) {
                    continue;
                }
                if (!remaining) {
                    throw std::length_error("Point comparison budget exhausted");
                }
                --remaining;
                auto q = input[it->index].position;
                if (std::hypot(p.x - q.x, p.y - q.y, p.z - q.z) <= radius && --required == 0) {
                    return true;
                }
            }
        }
    }
    return false;
}

} // namespace

std::vector<Finding> points(std::span<const scene::Point> input, double radius, size_t neighbors,
                            size_t comparisons, data::Limits limits) {
    limits.check(input.size());
    if (!std::isfinite(radius) || radius <= 0) {
        throw std::invalid_argument("Invalid outlier radius");
    }
    std::vector<Finding> out;
    size_t used = 0;
    limits.charge(used, input.size(), sizeof(Row));
    auto emit = [&](Finding f) {
        limits.emit(out.size() + 1);
        limits.charge(used, 1, sizeof(Finding));
        out.push_back(f);
    };
    std::vector<Row> rows;
    rows.reserve(input.size());
    for (size_t i = 0; i < input.size(); ++i) {
        limits.check();
        auto [x, y, z] = input[i].position;
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
            emit({input[i].ref, Fault::nonfinite});
            continue;
        }
        rows.push_back({{bin(x, radius), bin(y, radius), bin(z, radius)}, i});
    }
    std::ranges::sort(rows, {}, [&](auto &r) {
        auto p = input[r.index].position;
        return std::tuple{r.cell, p.x, p.y, p.z, r.index};
    });
    size_t n = 0;
    for (auto row : rows) {
        auto &point = input[row.index];
        if (n && point.position == input[rows[n - 1].index].position) {
            emit({point.ref, Fault::duplicate, input[rows[n - 1].index].ref});
        } else {
            rows[n++] = row;
        }
    }
    rows.resize(n);
    for (auto &row : rows) {
        limits.check();
        if (neighbors && !supported(row, rows, input, radius, neighbors, comparisons)) {
            emit({input[row.index].ref, Fault::isolated});
        }
    }
    return out;
}

std::vector<Finding> depths(scene::Source source, scene::Id first,
                            std::span<const scene::Reading> input,
                            std::span<const scene::Reading> reference, double tolerance,
                            data::Limits limits) {
    limits.check(input.size());
    if ((!reference.empty() && reference.size() != input.size()) || !std::isfinite(tolerance) ||
        tolerance < 0) {
        throw std::invalid_argument("Invalid depth comparison");
    }
    if (!input.empty() && input.size() - 1 > std::numeric_limits<scene::Id>::max() - first) {
        throw std::overflow_error("Pixel index overflow");
    }
    std::vector<Finding> out;
    std::array<std::optional<double>, 512> errors;
    size_t used = 0;
    for (size_t i = 0; i < input.size();) {
        limits.check();
        size_t n = std::min(input.size() - i, errors.size());
        if (!reference.empty()) {
            scene::depth_error(input.subspan(i, n), reference.subspan(i, n),
                               std::span(errors).first(n));
        }
        for (size_t j = 0; j < n; ++j) {
            auto &value = input[i + j];
            Finding f{{source, first + i + j}, Fault::invalid_depth};
            if (value.valid && std::isfinite(value.raw) &&
                (!value.meters || (*value.meters > 0 && std::isfinite(*value.meters)))) {
                if (reference.empty()) {
                    continue;
                }
                auto &other = reference[i + j];
                if (!other.valid || !std::isfinite(other.raw) || !errors[j] ||
                    !std::isfinite(*errors[j]) || *other.meters <= 0) {
                    f.fault = Fault::unmeasured;
                } else if (std::abs(*errors[j]) > tolerance) {
                    f.fault = Fault::misaligned;
                    f.residual_m = errors[j];
                } else {
                    continue;
                }
            }
            limits.emit(out.size() + 1);
            limits.charge(used, 1, sizeof(Finding));
            out.push_back(f);
        }
        i += n;
    }
    return out;
}

} // namespace didpix::apps::cleaner
