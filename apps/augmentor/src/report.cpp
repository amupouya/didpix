#include <didpix/apps/augmentor/report.hpp>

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

struct Object {
    Footprint footprint;
    const Outcome *last = nullptr;
    size_t end = 0;
};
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
        std::map<data::Id, size_t> order;
        for (auto stage : run.stages) {
            if (!order.emplace(stage, order.size()).second) {
                throw std::invalid_argument("Repeated operation");
            }
        }
        std::map<std::pair<ann::ClassId, ann::ObjectKey>, Object> objects;
        for (auto &row : run.rows) {
            limits.check();
            auto &object = objects[{row.witness.category, row.witness.object}];
            if (!object.last || row.original.area > object.footprint.area) {
                object.footprint = row.original;
            }
            size_t end =
                row.dropped() ? (row.stage ? order.at(*row.stage) + 1 : 0) : order.size() + 1;
            if (!object.last || end > object.end) {
                object.last = &row;
                object.end = end;
            }
        }
        for (auto &[key, object] : objects) {
            limits.check();
            auto &last = *object.last;
            bool drop = last.dropped();
            count(out.total, drop);
            count(out.classes[key.first], drop);
            count(out.scales[scale(object.footprint, bins)], drop);
            count(out.locations[cell(object.footprint, run.source, bins)], drop);
            count(out.seeds[run.seed.seed], drop);
            for (size_t i = 0; i < run.stages.size() && i < object.end; ++i) {
                auto stage = run.stages[i];
                bool removed = drop && last.stage == stage;
                count(out.operations[stage], removed);
                count(out.class_operations[{key.first, stage}], removed);
            }
            if (drop) {
                limits.emit(out.losses.size() + 1);
                limits.charge(bytes, 1, sizeof(Loss));
                out.losses.push_back({run.source.ref, run.seed, last});
            }
        }
    }
    return out;
}

} // namespace didpix::apps::augmentor
