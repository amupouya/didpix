#include <didpix/eval/depth.hpp>

#include <cmath>
#include <stdexcept>

namespace didpix::eval {
namespace {
std::optional<double> meters(const scene::Reading &r) {
    if (!r.valid) {
        return {};
    }
    if (!r.meters || !*r.meters || *r.meters < 0 || !std::isfinite(*r.meters)) {
        throw std::invalid_argument("Expected positive metric depth");
    }
    return r.meters;
}
} // namespace

DepthReport depth(std::span<const scene::Reading> p, std::span<const scene::Reading> r,
                  double factor, std::stop_token stop) {
    if (p.size() != r.size() || !(factor > 1 && std::isfinite(factor))) {
        throw std::invalid_argument("Invalid depth comparison");
    }
    DepthReport out{};
    out.total = r.size();
    long double sum = 0, squared = 0, relative = 0, worst = -1;
    size_t hits = 0;
    for (size_t i = 0; i < r.size(); ++i) {
        if ((i & 4095) == 0 && stop.stop_requested()) {
            throw std::runtime_error("Depth evaluation cancelled");
        }
        auto truth = meters(r[i]);
        if (!truth) {
            continue;
        }
        ++out.valid;
        auto actual = meters(p[i]);
        if (!actual) {
            continue;
        }
        ++out.paired;
        long double a = *actual, b = *truth, d = std::abs(a - b);
        sum += d;
        squared += d * d;
        relative += d / b;
        if (std::max(a / b, b / a) < factor) {
            ++hits;
        }
        if (d > worst) {
            worst = d;
            out.worst = i;
        }
    }
    out.coverage = ratio(out.paired, out.valid, Missing::no_references);
    out.mae_m = ratio(sum, out.paired, Missing::no_matches);
    out.rmse_m = ratio(out.paired ? std::sqrt(squared / out.paired) : 0, out.paired ? 1 : 0,
                       Missing::no_matches);
    out.abs_relative = ratio(relative, out.paired, Missing::no_matches);
    out.delta = ratio(hits, out.paired, Missing::no_matches);
    return out;
}
} // namespace didpix::eval
