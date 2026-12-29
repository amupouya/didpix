#include <didpix/eval/threshold.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace didpix::eval {
Decision choose(const Curve &curve, Split split, Costs costs) {
    if (split != Split::validation || !std::isfinite(costs.fp) || !std::isfinite(costs.fn) ||
        costs.fp < 0 || costs.fn < 0 || !(costs.fp || costs.fn)) {
        throw std::invalid_argument("Expected validation and nonnegative costs");
    }
    if (!curve.references && curve.points.empty()) {
        throw std::invalid_argument("Empty tuning population");
    }
    auto cost = [&](Counts c) {
        auto v = c.fp * costs.fp + c.fn * costs.fn;
        if (!std::isfinite(v)) {
            throw std::range_error("Decision cost overflow");
        }
        return v;
    };
    Counts empty{0, 0, curve.references};
    Decision best{{}, empty, cost(empty)};
    double last = 2;
    for (auto p : curve.points) {
        check_unit(p.threshold);
        if (p.threshold >= last || p.counts.tp > curve.references ||
            p.counts.fn != curve.references - p.counts.tp) {
            throw std::invalid_argument("Inconsistent score curve");
        }
        last = p.threshold;
        auto value = cost(p.counts);
        if (value < best.cost) {
            best = {p.threshold, p.counts, value};
        }
    }
    return best;
}

Calibration calibrate(std::span<const Trial> rows, size_t bins, std::stop_token stop) {
    if (!bins || bins > 65536) {
        throw std::invalid_argument("Calibration bin count outside [1,65536]");
    }

    struct Sum {
        size_t count = 0, hits = 0;
        long double total = 0;
    };

    std::vector<Sum> sums(bins);
    std::vector<Trial> ranked;
    ranked.reserve(rows.size());
    long double squared = 0;
    for (auto row : rows) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Calibration cancelled");
        }
        check_unit(row.confidence);
        auto &bin = sums[std::min(bins - 1, static_cast<size_t>(row.confidence * bins))];
        ++bin.count;
        bin.hits += row.correct;
        bin.total += row.confidence;
        double error = row.confidence - row.correct;
        squared += error * error;
        ranked.push_back(row);
    }
    Calibration out{};
    long double gap = 0;
    for (auto b : sums) {
        gap += std::abs(b.total - b.hits);
        out.bins.push_back({b.count, ratio(b.total, b.count, Missing::no_samples),
                            ratio(b.hits, b.count, Missing::no_samples)});
    }
    out.ece = ratio(gap, rows.size(), Missing::no_samples);
    out.brier = ratio(squared, rows.size(), Missing::no_samples);
    std::ranges::sort(ranked, std::greater{}, &Trial::confidence);
    size_t errors = 0;
    for (size_t i = 0; i < ranked.size(); ++i) {
        errors += !ranked[i].correct;
        if (i + 1 == ranked.size() || ranked[i].confidence != ranked[i + 1].confidence) {
            out.risk.push_back(
                {ranked[i].confidence, double(i + 1) / rows.size(), double(errors) / (i + 1)});
        }
    }
    return out;
}
} // namespace didpix::eval
