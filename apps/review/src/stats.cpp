#include <didpix/apps/review/stats.hpp>

#include <algorithm>

namespace didpix::apps::review {

namespace {

void count(Rates &rates, const Decision &d) {
    switch (d.event().verdict) {
    case ann::Verdict::correct:
        ++rates.corrected;
        [[fallthrough]];
    case ann::Verdict::confirm:
        ++rates.confirmed;
        if (!d.finding().flagged) {
            ++rates.unknown;
        } else if (!*d.finding().flagged) {
            ++rates.missed;
        }
        break;
    case ann::Verdict::reject:
        ++rates.rejected;
        break;
    default:
        ++rates.deferred;
    }
}

Rates measure(const Audit &report, size_t start, size_t end, data::Limits limits) {
    Rates rates;
    std::vector<ann::ClassId> classes;
    size_t bytes = 0;
    limits.charge(bytes, end - start, sizeof(ann::ClassId));
    classes.reserve(end - start);
    for (auto i = start; i < end; ++i) {
        limits.check();
        auto visit = report.visit(i);
        if (!visit) {
            continue;
        }
        ++rates.visits;
        if (visit->duration_ms > UINT64_MAX - rates.elapsed_ms) {
            throw std::overflow_error("Review time overflow");
        }
        rates.elapsed_ms += visit->duration_ms;
        if (auto id = report.queue().items[i].sample.category) {
            classes.push_back(*id);
        }
        for (auto &d : visit->decisions) {
            limits.check();
            count(rates, d);
        }
    }
    if (!std::ranges::is_sorted(classes)) {
        std::ranges::sort(classes);
    }
    rates.classes = std::unique(classes.begin(), classes.end()) - classes.begin();
    return rates;
}

} // namespace

std::optional<double> Rates::per_hour() const noexcept {
    if (!elapsed_ms) {
        return {};
    }
    return 3600000. * confirmed / elapsed_ms;
}

std::optional<double> Rates::override_rate() const noexcept {
    if (!confirmed && !rejected) {
        return {};
    }
    return double(corrected + rejected) / (confirmed + rejected);
}

Summary summary(const Audit &report, data::Limits limits) {
    auto &q = report.queue();
    limits.check(q.items.size());
    return {measure(report, q.audit, q.items.size(), limits), measure(report, 0, q.audit, limits),
            report.manifest().pending.size()};
}

Benchmark compare(const Audit &uniform, const Audit &ranked, data::Limits limits) {
    auto &a = uniform.queue();
    auto &b = ranked.queue();
    limits.check(a.items.size());
    limits.check(a.excluded.size());
    auto same = [](const Member &x, const Member &y) {
        return x.sample.ref == y.sample.ref && x.exclusion == y.exclusion;
    };
    if (a.config.mode != Mode::uniform || b.config.mode != Mode::ranked ||
        a.snapshot != b.snapshot || a.config.budget != b.config.budget ||
        a.items.size() != b.items.size() || a.audit != b.audit ||
        !std::ranges::equal(a.excluded, b.excluded, same)) {
        throw std::invalid_argument("Mismatched review cohorts or budgets");
    }
    for (size_t i = 0; i < a.audit; ++i) {
        if (a.items[i].sample.ref != b.items[i].sample.ref) {
            throw std::invalid_argument("Different audit samples");
        }
    }
    auto finish = [&](const Audit &report) {
        auto s = summary(report, limits);
        auto cap = a.config.budget.time_ms;
        if (s.pending || !s.work.visits ||
            (cap && (s.audit.elapsed_ms > cap || s.work.elapsed_ms > cap - s.audit.elapsed_ms))) {
            throw std::invalid_argument("Incomplete or over-budget review");
        }
        return s;
    };
    auto u = finish(uniform), r = finish(ranked);
    return {u, r, *r.work.per_hour() - *u.work.per_hour()};
}

} // namespace didpix::apps::review
