#include <didpix/apps/annotator/gallery.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::annotator {

namespace {

bool invalid(std::optional<double> x) {
    return x && (!std::isfinite(*x) || *x < 0);
}

template <class T>
bool matches(std::span<const T> values, std::optional<T> wanted) {
    return !wanted || std::ranges::find(values, *wanted) != values.end();
}

template <class T>
auto primary(std::span<const T> values) {
    return std::pair{values.empty(), values.empty() ? T{} : values.front()};
}

} // namespace

std::vector<std::size_t> gallery(std::span<const Item> input, Filter f, data::Limits limits) {
    limits.check(input.size());
    if (invalid(f.min_area) || invalid(f.max_area) ||
        (f.min_area && f.max_area && *f.max_area < *f.min_area) || f.order > Order::issue) {
        throw std::invalid_argument("Invalid gallery filter");
    }
    std::vector<std::size_t> out;
    // Every match emits exactly one index. Keep incremental accounting
    // when the budget admits a filtered subset but not the complete input.
    const bool bounded =
        input.size() > limits.output || input.size() > limits.bytes / sizeof(size_t);
    size_t bytes = 0;
    for (size_t i = 0; i < input.size(); ++i) {
        limits.check();
        auto &row = input[i];
        if (invalid(row.area)) {
            throw std::invalid_argument("Invalid gallery area");
        }
        if (!matches(row.classes, f.category) || !matches(row.issues, f.issue)) {
            continue;
        }
        if ((f.min_area || f.max_area) && (!row.area || (f.min_area && *row.area < *f.min_area) ||
                                           (f.max_area && *row.area > *f.max_area))) {
            continue;
        }
        if (bounded) {
            limits.emit(out.size() + 1);
            limits.charge(bytes, 1, sizeof(size_t));
        }
        out.push_back(i);
    }
    if (f.order != Order::queue) {
        std::ranges::sort(out, [&](size_t i, size_t j) {
            auto &a = input[i];
            auto &b = input[j];
            if (f.order == Order::area) {
                return std::pair{a.area.value_or(INFINITY), i} <
                       std::pair{b.area.value_or(INFINITY), j};
            }
            if (f.order == Order::category) {
                return std::pair{primary(a.classes), i} < std::pair{primary(b.classes), j};
            }
            return std::pair{primary(a.issues), i} < std::pair{primary(b.issues), j};
        });
    }
    return out;
}

Return resume(Bookmark saved, data::Version queue, std::span<const Item> current,
              data::Limits limits) {
    limits.check(current.size());
    if (saved.queue.id != queue.id) {
        throw std::invalid_argument("Different queue");
    }
    std::optional<size_t> found;
    for (size_t i = 0; i < current.size(); ++i) {
        limits.check();
        auto &a = current[i].focus;
        auto &b = saved.focus;
        if (a.sample.key != b.sample.key || a.target.document != b.target.document ||
            a.target.object.id != b.target.object.id) {
            continue;
        }
        if (found) {
            throw std::invalid_argument("Ambiguous gallery identity");
        }
        found = i;
    }
    if (!found) {
        return {Resume::missing, {}};
    }
    if (current[*found].focus != saved.focus) {
        return {Resume::changed, found};
    }
    return {saved.position == *found && queue == saved.queue ? Resume::same : Resume::moved, found};
}

} // namespace didpix::apps::annotator
