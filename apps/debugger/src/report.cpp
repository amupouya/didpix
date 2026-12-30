#include <didpix/apps/debugger/report.hpp>

#include <sstream>

namespace didpix::apps::debugger {

Audit check(const Timeline &actual, const Timeline &baseline, tensor::Tolerance tolerance,
            data::Limits limits) {
    if (!actual.session().same_inputs(baseline.session()) ||
        actual.session().pins() != baseline.session().pins()) {
        return {Verdict::incompatible, Advice::recapture, {}};
    }
    auto result = compare(actual, baseline, {}, tolerance, limits);
    bool insufficient = actual.size() == 0 || baseline.size() == 0 || result.incomplete();
    auto verdict = !result.first.empty() ? Verdict::fail
                   : insufficient        ? Verdict::inconclusive
                                         : Verdict::pass;
    Advice advice = Advice::none;
    if (insufficient) {
        advice = actual.size() <= 1 ? Advice::pixel_probe : Advice::recapture;
    } else if (verdict == Verdict::fail) {
        advice = Advice::inspect;
    }
    return {verdict, advice, std::move(result)};
}

DiagnosisReport explain(const History &history, bool final_only) {
    DiagnosisReport report{Advice::none, history.incomplete || final_only, {}, {}};
    for (auto &item : history.observations) {
        if (!item.first) {
            continue;
        }
        report.observed.push_back(item.port);
        if (!item.uncertain && !final_only) {
            report.established.push_back(item.port);
        }
    }
    if (final_only) {
        report.advice = Advice::pixel_probe;
    } else if (history.incomplete) {
        report.advice = Advice::recapture;
    } else if (!report.established.empty()) {
        report.advice = Advice::inspect;
    }
    return report;
}

std::string summary(const Audit &audit, bool redact, size_t limit) {
    constexpr std::array verdicts{"pass", "fail", "inconclusive", "incompatible"};
    constexpr std::array next{"none", "inspect", "recapture", "pixel_probe"};
    auto &result = audit.comparison;
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << "{\"verdict\":\"" << verdicts.at(size_t(audit.verdict)) << "\",\"advice\":\""
        << next.at(size_t(audit.advice)) << "\",\"truncated\":" << std::boolalpha
        << result.truncated << ",\"gaps\":" << result.gaps.size() << ",\"first\":[";
    bool comma = false;
    for (auto &d : result.first) {
        if (comma) {
            out << ',';
        }
        comma = true;
        out << "{\"uncertain\":" << d.uncertain << ",\"layout\":" << d.difference.layout
            << ",\"coordinates\":" << d.difference.coordinates << ",\"operation\":" << d.operation
            << ",\"wiring\":" << d.wiring << ",\"labels\":" << d.difference.labels
            << ",\"decisions\":" << d.difference.decisions << ",\"counts\":" << d.difference.counts;
        if (d.difference.values) {
            out << ",\"mismatches\":" << d.difference.values->mismatches;
        }
        if (!redact) {
            out << ",\"stage\":" << d.ports.actual.stage << ",\"port\":" << d.ports.actual.port;
        }
        out << "}";
        if (out.view().size() > limit) {
            throw std::length_error("Report limit");
        }
    }
    out << "]}";
    if (out.view().size() > limit) {
        throw std::length_error("Report limit");
    }
    return std::move(out).str();
}

} // namespace didpix::apps::debugger
