#pragma once
/// @file Bounded descriptions of real or generated inputs. Pixel storage belongs to the host.
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <vector>

namespace didpix::apps::benchmark {
struct Units {
    uint64_t items = 0, frames = 0, points = 0, voxels = 0, occupied = 0, bytes = 0;
    bool operator==(const Units &) const = default;
};

/// Checked accumulation, including on 32-bit hosts.
[[nodiscard]] Units operator+(Units a, Units b);
using Shape = std::vector<uint64_t>;

struct Sample {
    uint64_t id, revision;
    Shape shape;
    Units units{1};
    /// Optional ROI dimensions, distinct from the shape of the model input.
    Shape region{};
    bool operator==(const Sample &) const = default;
};

struct Workload {
    std::string source;
    bool synthetic = false;
    uint64_t seed = 0;
    std::vector<Sample> samples;
    bool operator==(const Workload &) const = default;
};

struct Window {
    size_t first, count;
    Units units;
    bool operator==(const Window &) const = default;
};

struct Layout {
    std::vector<Window> batches;
    std::map<Shape, size_t> shapes;
    Units total;
};

/// Group contiguous equal shapes, never reorder IDs or silently pad a tail.
[[nodiscard]] Layout partition(const Workload &, size_t batch, size_t limit = 1u << 22);
} // namespace didpix::apps::benchmark
