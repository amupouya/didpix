#include <didpix/eval/segment.hpp>
#include <didpix/mask/ops.hpp>

#include <stdexcept>

namespace didpix::eval {
Segmentation segment(const mask::Runs &prediction, const mask::Runs &reference,
                     const mask::Runs *ignore, size_t max_runs, std::stop_token stop) {
    auto count =
        ignore ? mask::tally(mask::combine(prediction, *ignore, mask::Op::subtract, max_runs, stop),
                             mask::combine(reference, *ignore, mask::Op::subtract, max_runs, stop),
                             stop)
               : mask::tally(prediction, reference, stop);
    Counts c{count.both, count.left_only, count.right_only};
    auto m = rates(c);
    return {c, m, m.f1};
}

double similarity(const mask::Runs &a, const mask::Runs &b, Use use, std::stop_token stop) {
    if (a.spans().empty() || b.spans().empty() || use < Use::regular || use > Use::crowd) {
        throw std::invalid_argument("Invalid instance mask or policy");
    }
    auto result = segment(a, b, nullptr, 0, stop);
    return use == Use::crowd ? *result.metrics.precision.value : *result.metrics.iou.value;
}
} // namespace didpix::eval
