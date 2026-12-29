#include <didpix/mask/edit.hpp>
#include <didpix/mask/ops.hpp>

namespace didpix::mask {

namespace {

// Express painting and erasing as set operations so both paths retain the same canonical run
// ordering.
Op operation(Ink action) {
    if (action == Ink::paint) {
        return Op::unite;
    }
    if (action == Ink::erase) {
        return Op::subtract;
    }
    throw std::invalid_argument("Unknown ink action");
}

} // namespace

Runs edit(const Runs &source, const Runs &ink, Ink action, std::size_t limit,
          const std::stop_token &stop) {
    return combine(source, ink, operation(action), limit, stop);
}

void edit(const Dense &source, const Dense &ink, Ink action, const Writable &out,
          const std::stop_token &stop) {
    combine(source, ink, operation(action), out, stop);
}

Patch preview(const Tiles &source, const Runs &ink, Ink action, TileBudget budget,
              const std::stop_token &stop) {
    if (source.shape() != ink.shape()) {
        throw std::invalid_argument("Ink shape mismatch");
    }
    (void)operation(action);
    auto fragments = partition(ink, source.block(), budget, stop);
    Patch result{source.shape(), source.block(), action, {}};
    fragments.visit(
        full(source.shape()),
        [&](Cell index, const Runs &marks) {
            const auto *old = source.find(index);
            if (!old && action == Ink::erase) {
                return;
            }
            const Runs empty(marks.shape());
            auto delta =
                combine(marks, old ? *old : empty,
                        action == Ink::paint ? Op::subtract : Op::intersect, budget.runs, stop);
            budget.runs -= delta.spans().size();
            if (!delta.spans().empty()) {
                result.changes.push_back({index, std::move(delta)});
            }
        },
        stop);
    return result;
}

void apply(Tiles &target, const Patch &patch, TileBudget budget, bool reverse,
           const std::stop_token &stop) {
    checkpoint(stop);
    if (patch.shape != target.shape() || patch.block != target.block()) {
        throw std::invalid_argument("Patch grid mismatch");
    }
    (void)operation(patch.action);
    if (patch.changes.size() > budget.tiles) {
        throw std::length_error("Patch tile budget exhausted");
    }
    const auto action = (patch.action == Ink::paint) != reverse ? Ink::paint : Ink::erase;
    std::vector<Tile> staged;
    staged.reserve(patch.changes.size());
    for (const auto &[key, changes] : patch.changes) {
        const auto *old = target.find(key);
        const Runs empty(extent(target.shape(), target.bounds(key)));
        const auto &base = old ? *old : empty;
        const auto status = tally(changes, base, stop);
        if ((action == Ink::paint && status.both) || (action == Ink::erase && status.left_only)) {
            throw std::invalid_argument("Patch conflicts with existing cells");
        }
        auto next = edit(base, changes, action, budget.runs, stop);
        budget.runs -= next.spans().size();
        staged.push_back({key, std::move(next)});
    }
    target.replace(std::move(staged), stop);
}

} // namespace didpix::mask
