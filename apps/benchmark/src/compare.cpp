#include <didpix/apps/benchmark/compare.hpp>
#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>

namespace didpix::apps::benchmark {
namespace {
double median(std::vector<double> &v) {
    const auto mid = v.begin() + (v.size() - 1) / 2;
    std::nth_element(v.begin(), mid, v.end());
    return *mid;
}

using Rounds = std::map<uint32_t, Tick>;

Rounds rounds(const Experiment &x, const Run &r) {
    const auto layout = partition(x.workload, r.spec.batch);
    Rounds m;
    for (const auto &b : r.blocks) {
        if (b.index >= x.protocol.blocks || !m.emplace(b.index, 0).second) {
            throw std::invalid_argument("Duplicate or unknown block");
        }
        if (complete(b, layout, r.spec.workers)) {
            m[b.index] = b.wall;
        }
    }
    return m;
}

std::vector<double> ratios(const Rounds &a, const Rounds &b) {
    std::vector<double> v;
    for (auto [id, t] : a) {
        auto it = b.find(id);
        if (t && it != b.end() && it->second) {
            v.push_back(static_cast<double>(it->second) / t);
        }
    }
    return v;
}

void estimate(Comparison &out, std::vector<double> &v, uint64_t seed) {
    out.time = median(v);
    std::vector<double> scratch(v.size());
    std::transform(v.begin(), v.end(), scratch.begin(), [](double x) { return 1 / x; });
    out.throughput = median(scratch);
    std::transform(v.begin(), v.end(), scratch.begin(),
                   [&](double x) { return std::abs(x - *out.time); });
    out.mad = median(scratch);
    if (v.size() < 5) {
        return;
    }
    std::mt19937_64 random(seed);
    std::uniform_int_distribution<size_t> pick(0, v.size() - 1);
    std::vector<double> draws(2000);
    for (auto &value : draws) {
        for (auto &x : scratch) {
            x = v[pick(random)];
        }
        value = median(scratch);
    }
    std::sort(draws.begin(), draws.end());
    out.lower = draws[49];
    out.upper = draws[1949];
}

bool equivalent(const Run &a, const Run &b, size_t count, const Requirements &rules) {
    auto &x = a.evidence;
    auto &y = b.evidence;
    validate(x);
    validate(y);
    if (x.proof != y.proof || x.samples != count || y.samples != count ||
        x.reference != y.reference) {
        return false;
    }
    if (x.proof == Proof::evaluation) {
        return x.metric == y.metric && *y.score >= rules.min_quality.value_or(*x.score);
    }
    return !rules.min_quality && x.proof == Proof::parity && x == y && !x.mismatches &&
           a.spec.model == b.spec.model && a.spec.sidecars == b.spec.sidecars;
}

void budgets(Comparison &out, const Requirements &rules, const Experiment &x, const Run &r) {
    if (rules.min_items_per_second || rules.max_request_p95) {
        auto s = summarize(x.workload, r.blocks);
        if (rules.min_items_per_second &&
            per_second(s.completed.items, s.wall).value_or(0) < *rules.min_items_per_second) {
            out.reasons.push_back("Throughput below requirement");
        }
        if (rules.max_request_p95 && (!s.request.p95 || s.request.count != s.completed.items ||
                                      *s.request.p95 > *rules.max_request_p95)) {
            out.reasons.push_back("Request P95 unavailable or over budget");
        }
    }
    if (!rules.max_peak) {
        return;
    }
    if (!rules.counter) {
        throw std::invalid_argument("Specify a memory scope");
    }
    for (auto &b : r.blocks) {
        bool found = false;
        for (auto &m : b.memory) {
            if (comparable(m, *rules.counter)) {
                found = true;
                if (m.peak > *rules.max_peak) {
                    out.reasons.push_back("Memory over budget");
                    return;
                }
            }
        }
        if (!found) {
            out.reasons.push_back("Memory scope unavailable");
            return;
        }
    }
}
} // namespace

Comparison compare(const Experiment &a, size_t ai, const Experiment &b, size_t bi,
                   const Requirements &rules) {
    const auto &x = a.runs.at(ai), &y = b.runs.at(bi);
    if ((rules.min_quality && !std::isfinite(*rules.min_quality)) ||
        (rules.min_items_per_second &&
         (!std::isfinite(*rules.min_items_per_second) || *rules.min_items_per_second < 0))) {
        throw std::invalid_argument("Invalid budget");
    }
    Comparison out;
    auto invalid = [&](std::string reason) {
        out.verdict = Verdict::invalid;
        out.reasons.push_back(std::move(reason));
        return out;
    };
    if (&a != &b && (a.workload != b.workload || a.protocol != b.protocol)) {
        return invalid("Different workload or protocol");
    }
    try {
        out.axes = changes(x.spec, y.spec);
    } catch (const std::invalid_argument &) {
        return invalid("Incompatible conditions");
    }
    for (auto axis : out.axes) {
        if (std::ranges::find(rules.allowed, axis) == rules.allowed.end()) {
            return invalid("Undeclared change in " + name(axis));
        }
    }
    if (!x.excluded.empty() || !y.excluded.empty()) {
        return invalid("Excluded configuration");
    }
    auto base = rounds(a, x);
    auto paired = ratios(base, rounds(b, y));
    out.pairs = paired.size();
    out.missing = a.protocol.blocks - out.pairs;
    if (out.pairs) {
        estimate(out, paired, a.protocol.seed);
    }
    if (out.missing || !x.issue.empty() || !y.issue.empty()) {
        out.reasons.push_back("Incomplete or failed rounds");
    }
    if (x.evidence.mismatches || y.evidence.mismatches) {
        return invalid("Output mismatch");
    }
    if (!equivalent(x, y, a.workload.samples.size(), rules)) {
        out.reasons.push_back("Quality unverified or below requirement");
    }
    budgets(out, rules, b, y);
    if (rules.control) {
        auto &c = a.runs.at(*rules.control);
        if (*rules.control == ai || (&a == &b && *rules.control == bi) || x.spec != c.spec) {
            return invalid("Invalid A/A control");
        }
        auto control = ratios(base, rounds(a, c));
        if (control.size() == a.protocol.blocks && !control.empty() && c.issue.empty() &&
            c.excluded.empty() && equivalent(x, c, a.workload.samples.size(), {})) {
            double noise = 0;
            for (auto v : control) {
                noise = std::max(noise, std::abs(v - 1));
            }
            out.noise = noise;
        }
    }
    if (x.spec.profiling) {
        out.reasons.push_back("Profiling run");
    }
    if (!out.noise) {
        out.reasons.push_back("Missing independent A/A control");
    }
    if (!out.lower) {
        out.reasons.push_back("Fewer than five pairs");
    }
    if (!out.reasons.empty()) {
        return out;
    }
    out.verdict = *out.upper < 1 - *out.noise   ? Verdict::improved
                  : *out.lower > 1 + *out.noise ? Verdict::regressed
                                                : Verdict::inconclusive;
    return out;
}
} // namespace didpix::apps::benchmark
