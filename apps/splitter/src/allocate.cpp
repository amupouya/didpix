#include <didpix/apps/splitter/allocate.hpp>
#include <didpix/apps/splitter/balance.hpp>
#include <didpix/apps/splitter/random.hpp>
#include <didpix/apps/splitter/time.hpp>
#include <algorithm>
#include <tuple>

namespace didpix::apps::splitter {
namespace {
using Id = data::Id;
constexpr size_t unset = SIZE_MAX;

struct Unit {
    size_t index, size, block = 0;
    Id rarity = UINT64_MAX;
    size_t choices = 0;
};

struct Choice {
    size_t partition;
    Gain gain;
    bool fits;
    double deficit;
};

struct Frame {
    size_t count = 0, next = 0;
};

// One row of the candidate matrix is reused whenever the search returns
// to this depth. A prefix never changes while its alternatives are tried.
class Search {
public:
    Search(const Initial &initial, const Request &request, const Options &options,
           std::span<const Target> desired, const Timeline &time);

    void run();
    size_t attempts = 0;
    bool limited = false, found = false;
    std::vector<size_t> best;
    Constraints reasons;

private:
    const Options &options_;
    std::span<const Target> desired_;
    bool chronological_;
    Balance balance_;
    std::vector<data::Partition> parts_;
    std::vector<Unit> order_;
    std::vector<size_t> counts_, current_;
    std::vector<unsigned char> eligible_;
    std::vector<Choice> scratch_;
    std::vector<size_t> choices_;
    std::vector<Frame> stack_;
    size_t error_ = SIZE_MAX;

    void prepare(size_t depth);
    void record();
};

Search::Search(const Initial &initial, const Request &request, const Options &options,
               std::span<const Target> desired, const Timeline &time)
    : options_(options), desired_(desired), chronological_(request.rules.chronological),
      balance_(initial, desired, request.rules.support, request.rules.quotas, options.limits) {
    auto &limits = options.limits;
    const auto &units = initial.check.report().units;
    auto n = units.size(), p = desired.size();
    size_t bytes = 0;
    limits.charge(bytes, n, sizeof(Unit) + sizeof(Frame) + 4 * sizeof(size_t));
    reasons.impossible_label = balance_.impossible();
    size_t remaining = 0;
    for (const auto &unit : units) {
        remaining += unit.size;
    }
    for (const auto &part : request.rules.partitions) {
        remaining -= std::min(remaining, part.capacity);
    }
    reasons.insufficient_capacity = remaining != 0;
    if (remaining || reasons.impossible_label) {
        return;
    }
    limits.charge(bytes, p, sizeof(data::Partition) + sizeof(size_t) + sizeof(Choice));
    size_t stride = 0;
    limits.charge(stride, p, sizeof(size_t) + sizeof(unsigned char));
    limits.charge(bytes, n, stride);
    parts_.assign(request.rules.partitions.begin(), request.rules.partitions.end());
    std::ranges::sort(parts_, {}, &data::Partition::id);
    counts_.resize(p);
    current_.assign(n, unset);
    eligible_.resize(n * p);
    choices_.resize(n * p);
    scratch_.resize(p);
    order_.reserve(n);

    // An excluded member may be the component leader. Test eligibility
    // using an active representative, while retaining the canonical leader.
    std::vector<size_t> representative(n, unset);
    const auto keys = initial.check.components().units();
    for (size_t i = 0; i < initial.rows.size(); ++i) {
        if (initial.rows[i].excluded) {
            continue;
        }
        auto it = std::ranges::lower_bound(units, keys[i].leader, {}, &data::Destination::leader);
        representative[size_t(it - units.begin())] = i;
    }
    auto append = [&](size_t u, size_t block) {
        limits.check();
        if (!units[u].size) {
            return;
        }
        Unit entry{u, units[u].size, block};
        if (options.stratified) {
            entry.rarity = balance_.rarity(u);
        }
        auto member = initial.rows.at(representative[u]).member;
        for (size_t j = 0; j < p; ++j) {
            auto ok = initial.check.eligible(member, parts_[j].id);
            eligible_[u * p + j] = ok;
            entry.choices += ok;
            reasons.restricted += !ok;
        }
        order_.push_back(entry);
    };
    if (chronological_) {
        for (auto m : time.moments) {
            append(m.unit, m.block);
        }
    } else {
        for (auto u : permutation(n, options.seed, limits)) {
            append(u, 0);
        }
        // Preserve the seeded order among equally constrained units.
        std::ranges::stable_sort(order_, {}, [](const Unit &u) {
            return std::tuple(u.choices, u.rarity, SIZE_MAX - u.size);
        });
    }
    stack_.resize(order_.size());
}

void Search::prepare(size_t depth) {
    const auto &unit = order_[depth];
    auto &frame = stack_[depth];
    frame = {};
    const auto p = parts_.size();
    auto choices = std::span(scratch_);
    for (size_t j = 0; j < p; ++j) {
        options_.limits.check();
        if (!eligible_[unit.index * p + j]) {
            continue;
        }
        if (unit.size > parts_[j].capacity - counts_[j]) {
            ++reasons.capacity;
            continue;
        }
        if (chronological_ && depth) {
            auto &previous = order_[depth - 1];
            auto rank = parts_[current_[previous.index]].order;
            if (parts_[j].order < rank ||
                (unit.block == previous.block && parts_[j].order != rank)) {
                ++reasons.chronology;
                continue;
            }
        }
        auto gain = balance_.gain(unit.index, j);
        if (!gain) {
            ++reasons.quota;
            continue;
        }
        if (!options_.stratified) {
            gain->balance = 0;
        }
        auto target = desired_[j].count;
        choices[frame.count++] = {j, *gain, counts_[j] + unit.size <= target,
                                  double(target) - double(counts_[j])};
    }

    auto prefer = [&](const Choice &a, const Choice &b) {
        // Fill earlier time ranks first. Skipping a rank is irreversible
        // inside a chronological branch, even for an underfilled partition.
        if (chronological_) {
            if ((a.deficit > 0) != (b.deficit > 0)) {
                return a.deficit > 0;
            }
            if (parts_[a.partition].order != parts_[b.partition].order) {
                return parts_[a.partition].order < parts_[b.partition].order;
            }
        }
        auto score = [](const Choice &c) {
            return std::tuple(c.gain.quota, c.fits, c.gain.balance, c.deficit,
                              SIZE_MAX - c.partition);
        };
        return score(a) > score(b);
    };
    std::ranges::sort(choices.first(frame.count), prefer);
    for (size_t j = 0; j < frame.count; ++j) {
        choices_[depth * p + j] = choices[j].partition;
    }
}

void Search::record() {
    if (!balance_.satisfied()) {
        ++reasons.quota;
        return;
    }
    size_t overflow = 0;
    for (size_t j = 0; j < counts_.size(); ++j) {
        if (counts_[j] > desired_[j].count) {
            overflow += counts_[j] - desired_[j].count;
        }
    }
    if (!found || overflow < error_) {
        found = true;
        error_ = overflow;
        best = current_;
    }
}

// Bounded iterative depth-first search avoids recursive stack growth.
// Exhausting the tree proves infeasibility. Hitting a budget never does.
void Search::run() {
    if (reasons.insufficient_capacity || reasons.impossible_label) {
        return;
    }
    const auto n = order_.size();
    if (!n) {
        record();
        return;
    }
    if (std::ranges::any_of(order_, [](auto u) { return !u.choices; })) {
        return;
    }
    size_t depth = 0;
    prepare(0);
    for (;;) {
        options_.limits.check();
        if (depth == n) {
            record();
            if (!error_) {
                return;
            }
        } else if (auto &frame = stack_[depth]; frame.next < frame.count) {
            if (attempts >= n && attempts - n >= options_.retries) {
                limited = true;
                return;
            }
            auto p = choices_[depth * parts_.size() + frame.next++];
            auto &unit = order_[depth];
            balance_.place(unit.index, p);
            current_[unit.index] = p;
            counts_[p] += unit.size;
            ++attempts;
            if (++depth < n) {
                prepare(depth);
            }
            continue;
        }
        if (!depth) {
            return;
        }
        auto &unit = order_[--depth];
        counts_[current_[unit.index]] -= unit.size;
        current_[unit.index] = unset;
        balance_.undo(unit.index);
    }
}

// Preserve each member's source reference and prior assignment. Only the
// proposed destination changes, and only after a complete feasible placement.
void apply(Initial &initial, std::span<const Target> desired, const Search &search) {
    auto keys = initial.check.components().units();
    const auto &units = initial.check.report().units;
    for (size_t i = 0; i < keys.size(); ++i) {
        auto &row = initial.rows[i];
        if (row.excluded) {
            continue;
        }
        auto it = std::ranges::lower_bound(units, keys[i].leader, {}, &data::Destination::leader);
        row.assigned = desired[search.best[size_t(it - units.begin())]].partition;
    }
}

} // namespace

Allocation allocate(const Request &request, const Options &options) {
    const auto &limits = options.limits;
    auto rules = request.rules;
    auto links = groups(request.facts, rules.hard, options.similarity, limits);
    rules.hard = links.hard;
    auto initial =
        locks(request.members, links.facts, request.lineage, rules, options.preserve, limits);
    const auto &report = initial.check.report();
    const auto active = std::ranges::count(initial.rows, false, &data::Assignment::excluded);
    auto desired = targets(active, request.weights, limits);
    if (!std::ranges::equal(desired, report.counts, {}, &Target::partition,
                            &data::Count::partition)) {
        throw std::invalid_argument("Expected one weight per partition");
    }

    Timeline time;
    if (rules.chronological) {
        time = timeline(initial, rules.gap, limits);
    }
    auto status = Status::infeasible;
    size_t attempts = 0;
    bool limited = false;
    Constraints reasons;
    const auto frozen_removal = [&](const data::Assignment &row) {
        if (!row.excluded || !row.previous) {
            return false;
        }
        return row.fixed ||
               std::ranges::find(rules.partitions, *row.previous, &data::Partition::id)->closed;
    };
    if (time.unknown || !report.complete) {
        status = Status::incomplete;
    } else if (!std::ranges::any_of(initial.rows, frozen_removal)) {
        Search search(initial, request, options, desired, time);
        search.run();
        attempts = search.attempts;
        limited = search.limited;
        reasons = search.reasons;
        if (search.found) {
            apply(initial, desired, search);
            initial.check = data::Split(initial.rows, links.facts, request.lineage, rules, limits);
            if (!initial.check.report().valid()) {
                throw std::logic_error("Allocation failed independent validation");
            }
        }
        if (initial.check.report().valid()) {
            bool exact = std::ranges::equal(desired, initial.check.report().counts, {},
                                            &Target::count, &data::Count::assigned);
            status = exact ? Status::matched : Status::approximate;
        } else if (limited) {
            status = Status::exhausted;
        }
    }
    limits.check();
    return {options.seed,
            status,
            attempts,
            limited,
            reasons,
            time.unknown,
            std::move(desired),
            std::move(links),
            std::move(initial.rows),
            std::move(initial.check)};
}
} // namespace didpix::apps::splitter
