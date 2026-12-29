#include <didpix/apps/doctor/repair.hpp>
#include <didpix/ann/schema.hpp>
#include <algorithm>
#include <numeric>
#include <tuple>

namespace didpix::apps::doctor {

std::optional<Clip> preview(const Report &report, std::size_t finding, data::Ref sample,
                            const Box &current, geo::XYXY bounds) {
    report.require(sample);
    if (finding >= report.findings().size()) {
        throw std::out_of_range("Unknown finding");
    }
    const auto &issue = report.findings()[finding];
    const auto &at = issue.where;
    if (issue.check != Check::boxes || issue.rule != Rule::outside || at.sample != sample ||
        at.object != current.focus || at.subject != current.id || at.detail != current.label) {
        throw std::invalid_argument("Stale or incompatible clip request");
    }
    auto result = geo::clip(current.value, bounds);
    if (!result.box) {
        return {};
    }
    if (*result.box == current.value) {
        throw std::invalid_argument("Box already inside");
    }
    return Clip{report.version(), sample, current, bounds, *result.box, result.visibility};
}

std::vector<Repetition> repetitions(const Report &report, const data::Sample &sample,
                                    data::Limits limits) {
    report.require(sample.ref);
    limits.check(sample.labels.size());
    std::size_t bytes = 0;
    using Key = std::pair<data::Focus, ann::ClassId>;
    std::vector<Key> flagged;
    for (const auto &item : report.findings()) {
        limits.check();
        if (item.rule != Rule::duplicate_label || item.where.sample != sample.ref) {
            continue;
        }
        if (!item.where.object || !item.where.detail) {
            throw std::invalid_argument("Incomplete duplicate evidence");
        }
        limits.charge(bytes, 1, sizeof(Key));
        flagged.emplace_back(*item.where.object, *item.where.detail);
    }
    if (flagged.empty()) {
        return {};
    }
    std::ranges::sort(flagged);
    limits.charge(bytes, sample.labels.size(), sizeof(std::size_t));
    std::vector<std::size_t> order(sample.labels.size());
    std::iota(order.begin(), order.end(), 0);
    std::ranges::sort(order, {}, [&](auto i) {
        const auto &l = sample.labels[i];
        return std::tuple{l.focus, l.label, i};
    });
    std::vector<Repetition> result;
    for (std::size_t i = 0; i < order.size();) {
        limits.check();
        auto first = order[i++];
        const auto &a = sample.labels[first];
        bool identical = true;
        const auto begin = i;
        while (i < order.size()) {
            const auto &b = sample.labels[order[i]];
            if (a.focus != b.focus || a.label != b.label) {
                break;
            }
            identical &= a.uncertain == b.uncertain;
            ++i;
        }
        if (!identical || !std::ranges::binary_search(flagged, Key{a.focus, a.label})) {
            continue;
        }
        for (auto j = begin; j < i; ++j) {
            limits.emit(result.size() + 1);
            limits.charge(bytes, 1, sizeof(Repetition));
            result.push_back({sample.ref, a, first, order[j]});
        }
    }
    return result;
}

Queue review(const Report &report, Severity minimum, data::Limits limits) {
    if (static_cast<unsigned>(minimum) > static_cast<unsigned>(Severity::error)) {
        throw std::invalid_argument("Unknown review severity");
    }
    limits.check(report.findings().size());
    std::vector<data::Subject> items;
    std::vector<std::size_t> unbound;
    std::size_t bytes = 0;
    for (auto i : report.grouped()) {
        limits.check();
        const auto &item = report.findings()[i];
        if (item.severity < minimum) {
            continue;
        }
        auto &at = item.where;
        if (!at.sample && !at.peer) {
            limits.charge(bytes, 1, sizeof(std::size_t));
            limits.emit(unbound.size() + 1);
            unbound.push_back(i);
        }
        for (const auto &ref : {at.sample, at.peer}) {
            if (!ref) {
                continue;
            }
            limits.charge(bytes, 1, sizeof(data::Subject));
            items.push_back({*ref});
        }
    }
    return {data::Selection(report.version(), data::Level::sample, items, limits),
            std::move(unbound), report.complete()};
}

} // namespace didpix::apps::doctor
