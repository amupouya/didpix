#include <didpix/apps/evaluator/curve.hpp>

#include <algorithm>

namespace didpix::apps::evaluator {

eval::Grid curves(const Evidence &e, std::span<const double> levels, data::Limits limits,
                  size_t cache_pairs) {
    auto base = e.protocol().matching;
    if (!e.model().complete_scores || base.class_agnostic || levels.empty() ||
        !(levels.front() > 0)) {
        throw std::invalid_argument("Class AP requires full score lists and positive overlaps");
    }
    limits.check(levels.size());
    limits.check(e.predictions().size());
    limits.check(e.references().size());
    limits.emit(levels.size());
    size_t bytes = 0;
    limits.charge(bytes, levels.size(), sizeof(eval::Level) + sizeof(eval::Metric));
    limits.charge(bytes, e.predictions().size(), sizeof(eval::Event));
    limits.charge(bytes, e.references().size(), sizeof(eval::Event));
    // Keep room for every possible score point and class before borrowing
    // spare bytes for the optional cross-level similarity cache.
    if (limits.bytes != data::Limits::unlimited) {
        auto available = limits.bytes - bytes;
        auto per_level = available / levels.size();
        auto classes =
            std::min(e.protocol().classes.size(), e.predictions().size() + e.references().size());
        constexpr auto entry = sizeof(eval::Id) + sizeof(eval::Curve);
        if (classes > per_level / entry ||
            e.predictions().size() > (per_level - classes * entry) / sizeof(eval::Point)) {
            cache_pairs = 0;
        } else {
            auto reserve =
                levels.size() * (classes * entry + e.predictions().size() * sizeof(eval::Point));
            cache_pairs = std::min(cache_pairs, (available - reserve) / sizeof(double));
        }
    }
    base.confidence = 0;
    eval::Grid grid{e.protocol().interpolation, e.roster().size(), {}, {}};
    std::vector<eval::Metric> aps;
    grid.levels.reserve(levels.size());
    aps.reserve(levels.size());
    auto quality = [&](size_t i, size_t j) { return e.similarity(i, j, limits.stop); };
    auto level = [&](eval::Matches &&m) {
        limits.check();
        auto summary = eval::summarize(m, grid.interpolation);
        limits.charge(bytes, summary.classes.size(), sizeof(eval::Id) + sizeof(eval::Curve));
        for (auto &[id, curve] : summary.classes) {
            limits.charge(bytes, curve.points.size(), sizeof(eval::Point));
        }
        aps.push_back(summary.map);
        grid.levels.push_back({m.protocol, std::move(summary), m.counts});
    };
    eval::sweep(e.predictions(), e.references(), quality, base, levels, level, limits.stop,
                cache_pairs);
    grid.map = eval::mean(aps);
    return grid;
}

} // namespace didpix::apps::evaluator
