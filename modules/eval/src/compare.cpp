#include <didpix/eval/compare.hpp>

#include <map>
#include <stdexcept>

namespace didpix::eval {
namespace {
Change validate(const Run &left, const Run &right) {
    const auto &a = left.versions;
    const auto &b = right.versions;
    if (a.data != b.data || a.schema != b.schema || a.similarity.empty() || a.frame.empty() ||
        a.units.empty() || a.visibility.empty() || a.similarity != b.similarity ||
        a.frame != b.frame || a.units != b.units || a.visibility != b.visibility ||
        left.matches.protocol != right.matches.protocol) {
        throw std::invalid_argument("Evaluation conditions differ");
    }
    if ((a.model == b.model) == (a.labels == b.labels)) {
        throw std::invalid_argument("Change exactly one model or label version");
    }
    return a.model == b.model ? Change::labels : Change::model;
}

struct Record {
    Sample sample;
    Difference delta;
    bool visited = false;
};

void collect(std::map<Id, Record> &rows, const Matches &matches, bool old, std::stop_token stop) {
    for (size_t i = 0; i < matches.events.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Comparison cancelled");
        }
        const auto &e = matches.events[i];
        auto key = e.reference ? e.reference->key : e.predicted.value().key;
        auto &d = rows.at(key.sample).delta;
        auto &c = old ? d.before : d.after;
        if (e.status == Status::hit) {
            ++c.tp;
        }
        if (e.status == Status::miss || e.status == Status::extra) {
            if (e.status == Status::miss) {
                ++c.fn;
            } else {
                ++c.fp;
            }
            (old ? d.old_errors : d.new_errors).push_back(i);
        }
    }
}
} // namespace

Comparison compare(const Run &left, const Run &right, std::stop_token stop) {
    auto change = validate(left, right);
    std::map<Id, Record> rows;
    if (left.roster.size() != right.roster.size()) {
        throw std::invalid_argument("Unmatched cohort size");
    }
    for (auto s : left.roster) {
        if (!rows.emplace(s.id, Record{s, {s.id, {}, {}, {}, {}}}).second) {
            throw std::invalid_argument("Repeated sample");
        }
    }
    for (auto s : right.roster) {
        auto &row = rows.at(s.id);
        if (row.visited || row.sample != s) {
            throw std::invalid_argument("Different sample or slice metadata");
        }
        row.visited = true;
    }
    collect(rows, left.matches, true, stop);
    collect(rows, right.matches, false, stop);
    Comparison result{change, rates(left.matches.counts), rates(right.matches.counts), {}};
    for (auto &[id, row] : rows) {
        if (!row.delta.old_errors.empty() || !row.delta.new_errors.empty()) {
            result.evidence.push_back(std::move(row.delta));
        }
    }
    return result;
}
} // namespace didpix::eval
