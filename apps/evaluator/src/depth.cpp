#include <didpix/apps/evaluator/depth.hpp>

#include <cmath>

namespace didpix::apps::evaluator {

Depth depth(const Roster &roster, std::span<const DepthPair> pairs, double factor,
            data::Limits limits) {
    if (pairs.size() != roster.size() || !std::isfinite(factor) || factor <= 1) {
        throw std::invalid_argument("Invalid depth coverage or ratio threshold");
    }
    limits.check(pairs.size());
    limits.emit(pairs.size());
    size_t bytes = 0, total = 0;
    limits.charge(bytes, pairs.size(), sizeof(DepthScore));
    Depth out{};
    out.factor = factor;
    out.samples.reserve(pairs.size());
    long double absolute = 0, squared = 0, relative = 0, hits = 0;
    for (auto &pair : pairs) {
        limits.check();
        auto n = pair.truth.size();
        auto source = roster.source(out.samples.size());
        if (source.calibration && *source.calibration != pair.calibration) {
            throw std::invalid_argument("Changed depth calibration");
        }
        if (!pair.width || !pair.height || n / pair.width != pair.height || n % pair.width ||
            source.ref != pair.sample) {
            throw std::invalid_argument("Mismatched depth grid or source");
        }
        if (n > limits.rows - total) {
            throw std::length_error("Depth pixel limit");
        }
        total += n;
        auto score = eval::depth(pair.prediction, pair.truth, factor, limits.stop);
        DepthScore row{pair.sample, pair.calibration, score, {}};
        out.valid += score.valid;
        out.paired += score.paired;
        if (score.paired) {
            auto i = *score.worst;
            row.worst = Pixel{i % pair.width, i / pair.width,
                              *pair.prediction[i].meters - *pair.truth[i].meters};
            auto weight = static_cast<long double>(score.paired);
            absolute += weight * *score.mae_m.value;
            squared += weight * *score.rmse_m.value * *score.rmse_m.value;
            relative += weight * *score.abs_relative.value;
            hits += weight * *score.delta.value;
        }
        out.samples.push_back(row);
    }
    out.coverage = eval::ratio(out.paired, out.valid, eval::Missing::no_references);
    auto mean = [&](long double n) {
        return eval::ratio(n, out.paired, eval::Missing::no_matches);
    };
    out.mae_m = mean(absolute);
    out.rmse_m = eval::ratio(out.paired ? std::sqrt(squared / out.paired) : 0, out.paired ? 1 : 0,
                             eval::Missing::no_matches);
    out.abs_relative = mean(relative);
    out.delta = mean(hits);
    return out;
}

} // namespace didpix::apps::evaluator
