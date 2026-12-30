#include <didpix/apps/review/rules.hpp>

#include <algorithm>
#include <tuple>

namespace didpix::apps::review {

namespace {

struct Change {
    ann::ClassId from, to;
    data::Ref group;
    Entry entry;
};

std::vector<Change> collect(const Scope &scope, const Audit &report,
                            const std::vector<bool> &reserved, data::Limits limits) {
    std::vector<Change> changes;
    changes.reserve(report.manifest().corrected.size());
    for (auto entry : report.manifest().corrected) {
        limits.check();
        auto &d = report.decision(entry);
        auto &before = d.finding().before;
        auto &after = d.result()->after;
        if (!before || !after || before->label == after->label) {
            continue;
        }
        auto &m = scope.members()[scope.index(d.finding().sample)];
        if (m.exclusion != Exclusion::none ||
            m.group != report.queue().items[entry.position].group) {
            throw std::invalid_argument("Changed correction cohort");
        }
        if (!reserved[scope.index(m.group)]) {
            changes.push_back({before->label, after->label, m.group, entry});
        }
    }
    std::ranges::sort(changes, {}, [](const Change &c) {
        return std::tuple{c.from, c.to, c.group, c.entry.position, c.entry.decision};
    });
    return changes;
}

} // namespace

std::vector<Rule> suggest(const Scope &scope, const Audit &report, size_t minimum_groups,
                          data::Limits limits) {
    auto &queue = report.queue();
    if (scope.snapshot() != queue.snapshot || minimum_groups < 2) {
        throw std::invalid_argument("Rules require a matching snapshot and independent groups");
    }
    auto members = scope.members();
    limits.check(members.size());
    limits.check(report.manifest().corrected.size());
    size_t bytes = 0;
    limits.charge(bytes, members.size(), 1 + sizeof(ann::ClassId));
    limits.charge(bytes, report.manifest().corrected.size(), sizeof(Change));
    std::vector<bool> reserved(members.size());
    for (size_t i = 0; i < queue.audit; ++i) {
        auto &pick = queue.items[i];
        auto &m = members[scope.index(pick.sample.ref)];
        if (m.group != pick.group || m.exclusion != Exclusion::none) {
            throw std::invalid_argument("Changed audit cohort");
        }
        reserved[scope.index(m.group)] = true;
    }
    auto changes = collect(scope, report, reserved, limits);
    if (changes.size() < minimum_groups) {
        return {};
    }
    std::vector<ann::ClassId> classes;
    classes.reserve(scope.eligible());
    for (auto &m : members) {
        limits.check();
        if (m.exclusion == Exclusion::none && m.sample.category &&
            !reserved[scope.index(m.group)]) {
            classes.push_back(*m.sample.category);
        }
    }
    std::ranges::sort(classes);
    std::vector<Rule> out;
    for (size_t i = 0; i < changes.size();) {
        limits.check();
        auto &first = changes[i];
        size_t end = i + 1, groups = 1;
        while (end < changes.size() && changes[end].from == first.from &&
               changes[end].to == first.to) {
            groups += changes[end].group != changes[end - 1].group;
            ++end;
        }
        if (groups >= minimum_groups) {
            limits.emit(out.size() + 1);
            limits.charge(bytes, 1, sizeof(Rule));
            limits.charge(bytes, groups, sizeof(Entry));
            Rule rule{first.from,
                      first.to,
                      end - i,
                      std::ranges::equal_range(classes, first.from).size(),
                      {}};
            rule.examples.reserve(groups);
            for (size_t j = i; j < end; ++j) {
                if (j == i || changes[j].group != changes[j - 1].group) {
                    rule.examples.push_back(changes[j].entry);
                }
            }
            out.push_back(std::move(rule));
        }
        i = end;
    }
    return out;
}

} // namespace didpix::apps::review
