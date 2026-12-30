#include <didpix/apps/evaluator/segment.hpp>

namespace didpix::apps::evaluator {

namespace {

void accumulate(std::uint64_t &total, std::uint64_t count) {
    if (count > UINT64_MAX - total) {
        throw std::overflow_error("Segmentation count overflow");
    }
    total += count;
}

} // namespace

Segments segment(const Roster &roster, std::span<const MaskPair> pairs, size_t max_runs,
                 data::Limits limits) {
    if (pairs.size() != roster.size()) {
        throw std::invalid_argument("Incomplete mask coverage");
    }
    limits.check(pairs.size());
    limits.emit(pairs.size());
    size_t bytes = 0;
    limits.charge(bytes, pairs.size(), sizeof(MaskScore));
    Segments result{};
    result.samples.reserve(pairs.size());
    long double sum = 0;
    size_t defined = 0;
    auto &pooled = result.pooled;
    for (auto &pair : pairs) {
        limits.check();
        if (roster.source(result.samples.size()).ref != pair.sample) {
            throw std::invalid_argument("Mask pair out of roster order");
        }
        auto s = eval::segment(pair.prediction, pair.truth, pair.ignore, max_runs, limits.stop);
        accumulate(pooled.counts.tp, s.counts.tp);
        accumulate(pooled.counts.fp, s.counts.fp);
        accumulate(pooled.counts.fn, s.counts.fn);
        if (s.metrics.iou.value) {
            sum += *s.metrics.iou.value;
            ++defined;
        }
        result.samples.push_back({pair.sample, pair.truth.shape(), s});
    }
    pooled.metrics = eval::rates(pooled.counts);
    pooled.dice = pooled.metrics.f1;
    result.mean_iou = eval::ratio(sum, defined, eval::Missing::empty_union);
    return result;
}

} // namespace didpix::apps::evaluator
