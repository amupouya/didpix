#include <didpix/apps/inference/compare.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::inference {

namespace {
bool same(const predict::Region &a, const predict::Region &b, predict::Tolerance t) {
    auto close = [&](double x, double y) {
        return std::abs(x - y) <= t.absolute + t.relative * std::abs(y);
    };
    auto ring = [&](const auto &x, const auto &y) {
        return std::ranges::equal(
            x, y, [&](auto u, auto v) { return close(u.x, v.x) && close(u.y, v.y); });
    };
    return a.score.label == b.score.label && close(a.score.value, b.score.value) &&
           close(a.bounds.x1, b.bounds.x1) && close(a.bounds.y1, b.bounds.y1) &&
           close(a.bounds.x2, b.bounds.x2) && close(a.bounds.y2, b.bounds.y2) &&
           std::ranges::equal(a.outline, b.outline, [&](const auto &x, const auto &y) {
               return ring(x.shell, y.shell) && std::ranges::equal(x.holes, y.holes, ring);
           });
}

State boundary(const predict::Trace &a, const predict::Trace &b, bool output,
               std::optional<predict::Difference> &diff, predict::Tolerance t,
               std::stop_token stop) {
    auto x = (output ? a.output : a.input).read();
    auto y = (output ? b.output : b.input).read();
    if (x.layout().shape() != y.layout().shape()) {
        return State::incompatible;
    }
    diff = predict::difference(a, b, output, t, stop);
    return diff->mismatches ? State::different : State::equal;
}
} // namespace

Comparison compare(const Batch &a, const Batch &b, const Policy &pa, const Policy &pb,
                   predict::Tolerance t, std::stop_token stop) {
    if (!a.profile || !b.profile || a.keys.empty() || a.keys != b.keys ||
        a.predictions.size() != a.keys.size() || b.predictions.size() != b.keys.size() ||
        a.profile->classes.version() != b.profile->classes.version() ||
        !std::isfinite(t.absolute) || !std::isfinite(t.relative) || t.absolute < 0 ||
        t.relative < 0) {
        throw std::invalid_argument("Unaligned comparison or invalid tolerance");
    }
    Comparison result{};
    result.tolerance = t;
    if (a.trace && b.trace) {
        result.states[0] = boundary(*a.trace, *b.trace, false, result.input, t, stop);
        result.states[1] = boundary(*a.trace, *b.trace, true, result.raw, t, stop);
    }
    for (size_t i = 0; i < a.keys.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Comparison cancelled");
        }
        const auto &x = a.predictions[i], &y = b.predictions[i];
        if (x.tile != y.tile || x.support() != y.support() ||
            x.path.origin().source != a.keys[i].source ||
            x.path.origin().revision != a.keys[i].revision || x.path.origin() != y.path.origin() ||
            x.path.input().width != y.path.input().width ||
            x.path.input().height != y.path.input().height) {
            throw std::invalid_argument("Mismatched source frames");
        }
        const auto selected = tune(*a.profile, x.regions, pa, stop).selection.kept;
        const auto reference = tune(*b.profile, y.regions, pb, stop).selection.kept;
        if (!std::ranges::equal(x.regions, y.regions,
                                [&](const auto &l, const auto &r) { return same(l, r, t); })) {
            result.decoded_changes.push_back(i);
        }
        if (!std::ranges::equal(selected, reference, [&](size_t l, size_t r) {
                return same(x.regions[l], y.regions[r], t);
            })) {
            result.selected_changes.push_back(i);
        }
    }
    result.states[2] = result.decoded_changes.empty() ? State::equal : State::different;
    result.states[3] = result.selected_changes.empty() ? State::equal : State::different;
    for (size_t i = 0; i < result.states.size(); ++i) {
        if (result.states[i] == State::different || result.states[i] == State::incompatible) {
            result.first_observed = static_cast<Boundary>(i);
            break;
        }
    }
    return result;
}

Pair paired(const predict::Worker &a, const predict::Worker &b, std::span<const Job> jobs,
            const Policy &pa, const Policy &pb, predict::Tolerance t, predict::Budget budget,
            std::stop_token stop) {
    if (jobs.empty() || jobs.size() > budget.items) {
        throw std::length_error("Pair requires one bounded batch");
    }
    auto one = [&](const predict::Worker &w) {
        Batch result;
        if (run(
                w, jobs, [&](Batch &&batch) { result = std::move(batch); }, budget, stop) !=
            jobs.size()) {
            throw std::runtime_error("Comparison cancelled");
        }
        return result;
    };
    auto x = one(a), y = one(b);
    auto report = compare(x, y, pa, pb, t, stop);
    return {std::move(x), std::move(y), std::move(report)};
}

} // namespace didpix::apps::inference
