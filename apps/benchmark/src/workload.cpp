#include <didpix/apps/benchmark/workload.hpp>
#include <stdexcept>
#include <unordered_set>

namespace didpix::apps::benchmark {
namespace {
uint64_t add(uint64_t a, uint64_t b) {
    if (b > UINT64_MAX - a) {
        throw std::overflow_error("Benchmark counter overflow");
    }
    return a + b;
}

void dimensions(const Shape &shape) {
    if (shape.size() > 64) {
        throw std::length_error("Rank limit");
    }
    uint64_t count = 1;
    for (auto axis : shape) {
        if (!axis || axis > UINT64_MAX / count) {
            throw std::invalid_argument("Invalid sample shape");
        }
        count *= axis;
    }
}
} // namespace

Units operator+(Units a, Units b) {
    return {add(a.items, b.items),   add(a.frames, b.frames),     add(a.points, b.points),
            add(a.voxels, b.voxels), add(a.occupied, b.occupied), add(a.bytes, b.bytes)};
}

Layout partition(const Workload &w, size_t batch, size_t limit) {
    if (w.source.empty() || w.samples.empty() || !batch) {
        throw std::invalid_argument("Empty workload or batch");
    }
    if (w.samples.size() > limit) {
        throw std::length_error("Workload limit");
    }
    std::unordered_set<uint64_t> ids;
    ids.reserve(w.samples.size());
    Layout result;
    for (size_t i = 0; i < w.samples.size(); ++i) {
        const auto &s = w.samples[i];
        if (!s.id || !s.revision || !ids.insert(s.id).second || s.units.items != 1 ||
            s.units.occupied > s.units.voxels) {
            throw std::invalid_argument("Invalid sample or duplicate ID");
        }
        dimensions(s.shape);
        dimensions(s.region);
        if (!i || result.batches.back().count == batch || s.shape != w.samples[i - 1].shape) {
            result.batches.push_back({i, 0, {}});
        }
        auto &b = result.batches.back();
        ++b.count;
        b.units = b.units + s.units;
        result.total = result.total + s.units;
        ++result.shapes[s.shape];
    }
    return result;
}
} // namespace didpix::apps::benchmark
