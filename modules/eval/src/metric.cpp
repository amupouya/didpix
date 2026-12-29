#include <didpix/eval/metric.hpp>

#include <cmath>
#include <stdexcept>

namespace didpix::eval {
Metric ratio(long double numerator, long double denominator, Missing missing) {
    if (!std::isfinite(numerator) || !std::isfinite(denominator) || denominator < 0 ||
        missing == Missing::none) {
        throw std::invalid_argument("Invalid metric inputs");
    }
    if (!denominator) {
        return {{}, missing};
    }
    double value = static_cast<double>(numerator / denominator);
    if (!std::isfinite(value)) {
        throw std::range_error("Metric overflow");
    }
    return {value, Missing::none};
}

Rates rates(Counts c) {
    long double hit = c.tp, extra = c.fp, miss = c.fn;
    return {ratio(hit, hit + extra, Missing::no_predictions),
            ratio(hit, hit + miss, Missing::no_references),
            ratio(2 * hit, 2 * hit + extra + miss, Missing::empty_union),
            ratio(hit, hit + extra + miss, Missing::empty_union)};
}

Metric mean(std::span<const Metric> measures) {
    long double sum = 0;
    size_t n = 0;
    for (auto m : measures) {
        if (m.value.has_value() != (m.reason == Missing::none)) {
            throw std::invalid_argument("Inconsistent missing metric");
        }
        if (m.value) {
            sum += *m.value;
            ++n;
        }
    }
    return ratio(sum, n, Missing::no_classes);
}

void check_unit(double value) {
    if (!(value >= 0 && value <= 1)) {
        throw std::invalid_argument("Expected a value in [0,1]");
    }
}
} // namespace didpix::eval
