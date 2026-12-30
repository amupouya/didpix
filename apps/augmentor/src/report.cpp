#include <didpix/apps/augmentor/report.hpp>

#include <algorithm>
#include <cmath>

namespace didpix::apps::augmentor {

std::optional<double> Counts::survival() const noexcept {
    if (!entered) {
        return {};
    }
    return double(entered - dropped) / entered;
}

namespace {
void count(Counts &c, bool dropped) {
    ++c.entered;
    c.dropped += dropped;
}

Scale scale(Footprint f, Bins bins) {
    if (!f.area) {
        return Scale::unknown;
    }
    if (*f.area < bins.small) {
        return Scale::small;
    }
    return *f.area < bins.large ? Scale::medium : Scale::large;
}

std::optional<size_t> cell(Footprint f, Source s, Bins b) {
    if (!f.center) {
        return {};
    }
    auto [x, y] = *f.center;
    if (!(x >= 0 && y >= 0 && x < s.width && y < s.height)) {
        return {};
    }
    return size_t(y * b.rows / s.height) * b.columns + size_t(x * b.columns / s.width);
}

using Rows = std::span<const Outcome *const>;
using Schedule = std::map<data::Id, size_t>;

auto identity(const Outcome *row) {
    return std::pair{row->witness.category, row->witness.object};
}

struct Object {
    Footprint footprint;
    const Outcome *last = nullptr;
    size_t end = 0;
};

// Summarize all attachments together. Keep the last surviving attachment
// and use input order to break ties within the same operation.
Object summarize(Rows rows, const Schedule &order) {
    Object object;
    for (auto row : rows) {
        if (!object.last || row->original.area > object.footprint.area) {
            object.footprint = row->original;
        }
        size_t end =
            row->dropped() ? (row->stage ? order.at(*row->stage) + 1 : 0) : order.size() + 1;
        if (!object.last || end > object.end) {
            object.last = row;
            object.end = end;
        }
    }
    return object;
}

void add(Counts &c, size_t entered, size_t dropped) {
    c.entered += entered;
    c.dropped += dropped;
}

void accumulate(Report &out, const Assessment &run, Bins bins, data::Limits limits, size_t &bytes) {
    Schedule order;
    for (auto stage : run.stages) {
        limits.check();
        if (!order.emplace(stage, order.size()).second) {
            throw std::invalid_argument("Repeated operation");
        }
    }
    std::vector<const Outcome *> sorted;
    sorted.reserve(run.rows.size());
    for (auto &row : run.rows) {
        sorted.push_back(&row);
    }
    std::ranges::sort(sorted, [](auto a, auto b) {
        auto left = identity(a), right = identity(b);
        return left == right ? a < b : left < right;
    });

    // Count terminal losses once, then recover the number entering each
    // operation from the previous survivors. No object-by-stage matrix.
    std::vector<size_t> exits(order.size() + 1);
    Rows rows = sorted;
    while (!rows.empty()) {
        auto category = rows.front()->witness.category;
        std::ranges::fill(exits, 0);
        size_t remaining = 0;
        while (!rows.empty() && rows.front()->witness.category == category) {
            limits.check();
            size_t n = 1;
            while (n < rows.size() && identity(rows[n]) == identity(rows.front())) {
                ++n;
            }
            auto object = summarize(rows.first(n), order);
            rows = rows.subspan(n);
            auto &last = *object.last;
            bool drop = last.dropped();
            ++remaining;
            count(out.total, drop);
            count(out.classes[category], drop);
            count(out.scales[scale(object.footprint, bins)], drop);
            count(out.locations[cell(object.footprint, run.source, bins)], drop);
            count(out.seeds[run.seed.seed], drop);
            if (drop) {
                ++exits[object.end];
                limits.emit(out.losses.size() + 1);
                limits.charge(bytes, 1, sizeof(Loss));
                out.losses.push_back({run.source.ref, run.seed, last});
            }
        }
        remaining -= exits[0];
        for (size_t i = 0; i < run.stages.size() && remaining; ++i) {
            auto stage = run.stages[i];
            add(out.operations[stage], remaining, exits[i + 1]);
            add(out.class_operations[{category, stage}], remaining, exits[i + 1]);
            remaining -= exits[i + 1];
        }
    }
}
} // namespace

Report report(std::span<const Assessment> runs, Bins bins, data::Limits limits) {
    if (!bins.columns || !bins.rows || bins.columns > SIZE_MAX / bins.rows ||
        !(bins.small >= 0 && bins.large > bins.small && std::isfinite(bins.large))) {
        throw std::invalid_argument("Invalid survival bins");
    }
    Report out;
    size_t total = 0, bytes = 0;
    for (auto &run : runs) {
        limits.check();
        auto &first = runs.front();
        if (run.recipe != first.recipe || run.policy != first.policy ||
            run.schema != first.schema) {
            throw std::invalid_argument("Mixed policy, schema or recipe revisions");
        }
        if (run.rows.size() > limits.rows - total) {
            throw std::length_error("Report input budget");
        }
        total += run.rows.size();
        accumulate(out, run, bins, limits, bytes);
    }
    return out;
}
} // namespace didpix::apps::augmentor
