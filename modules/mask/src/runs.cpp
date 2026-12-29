#include <didpix/mask/runs.hpp>
#include <algorithm>
#include <tuple>

namespace didpix::mask {

namespace {

void check(Shape s, Run r) {
    if (r.x0 >= r.x1 || r.x1 > s.width || r.y >= s.height || r.z >= s.depth) {
        throw std::invalid_argument("Invalid foreground interval");
    }
}

// Touching intervals in a row must already be coalesced. Overlap or reversed order indicates
// invalid input.
bool adjacent(Run a, Run b) {
    if (std::tie(a.z, a.y, a.x1) > std::tie(b.z, b.y, b.x0)) {
        throw std::invalid_argument("Overlapping or unordered foreground intervals");
    }
    return a.z == b.z && a.y == b.y && a.x1 == b.x0;
}

} // namespace

Runs::Runs(Shape s, std::vector<Run> runs) : shape_(s), runs_(std::move(runs)) {
    (void)cells(s);
    for (std::size_t i = 0; i < runs_.size(); ++i) {
        check(s, runs_[i]);
        if (i && adjacent(runs_[i - 1], runs_[i])) {
            throw std::invalid_argument("Nonmaximal foreground intervals");
        }
    }
}

std::size_t Runs::lower(Cell p) const {
    check_cell(shape_, p);
    const auto it = std::partition_point(runs_.begin(), runs_.end(), [&](Run r) {
        return std::tie(r.z, r.y, r.x1) <= std::tie(p.z, p.y, p.x);
    });
    return static_cast<std::size_t>(it - runs_.begin());
}

bool Runs::occupied(Cell p) const {
    const auto i = lower(p);
    if (i == runs_.size()) {
        return false;
    }
    const auto r = runs_[i];
    return r.z == p.z && r.y == p.y && r.x0 <= p.x;
}

void Builder::append(Run r) {
    check(out_.shape_, r);
    auto &rows = out_.runs_;
    if (!rows.empty() && adjacent(rows.back(), r)) {
        rows.back().x1 = r.x1;
        return;
    }
    if (rows.size() >= limit_) {
        throw std::length_error("Mask run budget exhausted");
    }
    if (rows.size() == rows.capacity()) {
        const auto n = rows.size();
        rows.reserve(n + std::min(limit_ - n, std::max<std::size_t>(1, n)));
    }
    rows.push_back(r);
}

Runs encode(const Dense &input, std::size_t limit, const std::stop_token &stop) {
    const auto s = shape(input);
    Builder out(s, limit);
    scan(input, full(s), [&](Run r) { out.append(r); }, stop);
    checkpoint(stop);
    return std::move(out).finish();
}

} // namespace didpix::mask
