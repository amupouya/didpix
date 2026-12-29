#include <didpix/apps/doctor/report.hpp>
#include <algorithm>
#include <numeric>
#include <tuple>

namespace didpix::apps::doctor {

Severity Policy::severity(Rule rule) const {
    auto level = overrides.at(static_cast<std::size_t>(rule));
    if (level) {
        return *level;
    }
    switch (rule) {
    case Rule::unknown_coverage:
    case Rule::uncertain_link:
    case Rule::small:
    case Rule::unverified:
    case Rule::unsupported:
        return Severity::warning;
    default:
        return Severity::error;
    }
}

Report::Report(data::Version snapshot, Policy policy, data::Limits limits, data::Version scope)
    : snapshot_(snapshot), scope_(scope), policy_(policy), limits_(limits) {
    for (auto level : policy_.overrides) {
        if (level && static_cast<unsigned>(*level) > static_cast<unsigned>(Severity::error)) {
            throw std::invalid_argument("Invalid diagnostic severity");
        }
    }
}

void Report::begin(Check check, std::size_t rows) {
    limits_.check(rows);
    checks_.set(static_cast<std::size_t>(check));
    current_ = check;
}

void Report::require(data::Ref ref) const {
    limits_.check();
    if (ref.key.dataset != snapshot_.id) {
        throw std::invalid_argument("Foreign dataset reference");
    }
}

void Report::add(Rule rule, Location where, std::optional<double> measured,
                 std::optional<double> expected) {
    limits_.check();
    if (where.sample) {
        require(*where.sample);
    }
    if (where.peer) {
        require(*where.peer);
    }
    if (where.object && !where.sample) {
        throw std::invalid_argument("Unbound diagnostic object");
    }
    if (current_ == Check::count) {
        throw std::logic_error("No active diagnostic check");
    }
    auto level = policy_.severity(rule);
    if (total_ == data::Limits::unlimited) {
        throw std::overflow_error("Diagnostic count");
    }
    if (items_.size() < limits_.output && items_.size() < limits_.bytes / sizeof(Finding)) {
        items_.push_back({current_, rule, level, where, measured, expected});
    }
    ++counts_[static_cast<std::size_t>(level)];
    ++total_;
}

std::size_t Report::count(Severity level) const {
    return counts_.at(static_cast<std::size_t>(level));
}

bool Report::complete() const noexcept {
    return checks_.any() && !incomplete_ && total_ == items_.size() &&
           !limits_.stop.stop_requested();
}

std::vector<std::size_t> Report::grouped() const {
    limits_.check();
    std::size_t bytes = 0;
    limits_.charge(bytes, items_.size(), sizeof(std::size_t));
    std::vector<std::size_t> order(items_.size());
    std::iota(order.begin(), order.end(), 0);
    std::ranges::sort(order, {}, [&](auto i) {
        const auto &f = items_[i];
        return std::tuple{-static_cast<int>(f.severity), f.where, f.rule, i};
    });
    limits_.check();
    return order;
}

} // namespace didpix::apps::doctor
