#include <didpix/apps/cleaner/keep.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::cleaner {

Choice keep(std::span<const Copy> copies, std::span<const Comparison> evidence,
            data::Limits limits) {
    limits.check(copies.size());
    if (copies.size() < 2) {
        throw std::invalid_argument("Expected a duplicate group");
    }
    auto better = [](const Copy &a, const Copy &b) {
        return a.sharpness == b.sharpness ? a.ref < b.ref : a.sharpness > b.sharpness;
    };
    std::vector<data::Ref> refs;
    std::vector<Transfer> objects;
    std::size_t used = 0;
    limits.charge(used, copies.size(), sizeof(data::Ref) + sizeof(size_t));
    refs.reserve(copies.size());
    bool complete = true;
    for (auto &c : copies) {
        if (!std::isfinite(c.sharpness) || c.sharpness < 0) {
            throw std::invalid_argument("Invalid sharpness");
        }
        complete &= c.complete;
        refs.push_back(c.ref);
        limits.charge(used, c.reviewed.size(), sizeof(Transfer));
        for (auto f : c.reviewed) {
            objects.push_back({c.ref, f});
        }
    }
    auto same_group = [](const data::Components &graph) {
        return std::ranges::all_of(
            graph.units(), [&](auto unit) { return unit.leader == graph.units().front().leader; });
    };
    limits.bytes -= used;
    bool identical = same_group(groups(refs, evidence, false, limits));
    if (!identical && !same_group(groups(refs, evidence, true, limits))) {
        throw std::invalid_argument("Disconnected inspection group");
    }
    auto sharpest = std::ranges::min_element(copies, better)->ref;
    Choice result{sharpest, {}, {}};
    // One occurrence per (object, source). Count coverage without comparing every pair of copies.
    std::ranges::sort(objects, {}, [](auto &o) { return std::pair{o.object, o.source}; });
    std::ranges::sort(refs);
    std::vector<size_t> count(refs.size());
    size_t distinct = 0;
    for (size_t i = 0; i < objects.size();) {
        limits.check();
        size_t j = i;
        bool present = false;
        while (j < objects.size() && objects[j].object == objects[i].object) {
            auto source = objects[j].source;
            if (j > i && source == objects[j - 1].source) {
                throw std::invalid_argument("Duplicate reviewed identity");
            }
            present |= source == sharpest;
            ++count[std::ranges::lower_bound(refs, source) - refs.begin()];
            ++j;
        }
        if (!present) {
            limits.emit(result.missing.size() + 1);
            size_t charge = 0;
            limits.charge(charge, 1, sizeof(Transfer));
            limits.bytes -= charge;
            result.missing.push_back(objects[i]);
        }
        ++distinct;
        i = j;
    }
    if (identical && complete) {
        const Copy *best = nullptr;
        for (auto &c : copies) {
            if (count[std::ranges::lower_bound(refs, c.ref) - refs.begin()] == distinct &&
                (!best || better(c, *best))) {
                best = &c;
            }
        }
        if (best) {
            result.representative = best->ref;
        }
    }
    return result;
}

} // namespace didpix::apps::cleaner
