#include <didpix/eval/curve.hpp>

#include <algorithm>
#include <stdexcept>

namespace didpix::eval {
namespace {
struct Ranked {
    double score;
    bool hit;
};

Curve build(std::span<const Ranked> rows, size_t positives, Interpolation style) {
    Curve out{positives, {{}, Missing::no_references}, {}};
    Counts current{0, 0, positives};
    std::vector<double> precision;
    precision.reserve(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].hit) {
            ++current.tp;
            --current.fn;
        } else {
            ++current.fp;
        }
        precision.push_back(double(current.tp) / (i + 1));
        if (i + 1 == rows.size() || rows[i].score != rows[i + 1].score) {
            out.points.push_back({rows[i].score, current});
        }
    }
    if (!positives) {
        return out;
    }
    // The suffix maximum is the precision envelope at every recall step.
    for (size_t i = precision.size(); i > 1; --i) {
        precision[i - 2] = std::max(precision[i - 2], precision[i - 1]);
    }
    long double total = 0;
    if (style == Interpolation::all_points) {
        for (size_t i = 0; i < rows.size(); ++i) {
            if (rows[i].hit) {
                total += precision[i];
            }
        }
        out.ap = ratio(total, positives, Missing::no_references);
    } else {
        size_t tick = 0, hits = 0;
        for (size_t i = 0; i < rows.size() && tick <= 100; ++i) {
            hits += rows[i].hit;
            while (tick <= 100 && 100.L * hits >= static_cast<long double>(tick) * positives) {
                total += precision[i];
                ++tick;
            }
        }
        out.ap = ratio(total, 101, Missing::no_references);
    }
    return out;
}
} // namespace

Summary summarize(const Matches &matches, Interpolation style) {
    if (matches.protocol.class_agnostic ||
        (style != Interpolation::all_points && style != Interpolation::recall_101)) {
        throw std::invalid_argument("Invalid class AP protocol");
    }

    struct Class {
        size_t count = 0;
        std::vector<Ranked> rows;
    };

    std::map<Id, Class> grouped;
    for (const auto &e : matches.events) {
        if (e.status == Status::hit || e.status == Status::miss) {
            ++grouped[e.reference.value().label].count;
        }
        if (e.status == Status::hit || e.status == Status::extra) {
            const auto &p = e.predicted.value();
            grouped[p.label].rows.push_back({p.score, e.status == Status::hit});
        }
    }
    Summary out{};
    std::vector<Metric> aps;
    for (const auto &[label, data] : grouped) {
        auto curve = build(data.rows, data.count, style);
        aps.push_back(curve.ap);
        out.classes.emplace(label, std::move(curve));
    }
    out.map = mean(aps);
    return out;
}

Grid evaluate(std::span<const Prediction> predictions, std::span<const Truth> references,
              const Similarity &quality, std::span<const double> thresholds, Protocol base,
              Interpolation style, std::stop_token stop) {
    Grid grid{style, 0, {}, {}};
    std::vector<Metric> aps;
    sweep(
        predictions, references, quality, base, thresholds,
        [&](Matches &&result) {
            grid.samples = result.samples;
            grid.levels.push_back({result.protocol, summarize(result, style), result.counts});
            aps.push_back(grid.levels.back().summary.map);
        },
        stop);
    grid.map = mean(aps);
    return grid;
}
} // namespace didpix::eval
