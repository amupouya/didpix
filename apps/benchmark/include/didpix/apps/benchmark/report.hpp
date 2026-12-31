#pragma once
/// @file Portable raw evidence and a self-contained offline view. All IDs must be public aliases.
#include <didpix/apps/benchmark/compare.hpp>
#include <string_view>

namespace didpix::apps::benchmark {
struct Pairing {
    size_t baseline, candidate;
    Requirements rules;
    bool operator==(const Pairing &) const = default;
};

struct Report {
    Experiment experiment;
    std::vector<Pairing> pairs;
    /// Optional opaque IDs for host-managed evidence. No embedded source buffers or paths.
    std::vector<std::string> references;
    bool operator==(const Report &) const = default;
};

/// Bounds apply before parsing. Comparisons are recomputed from raw evidence on display.
[[nodiscard]] std::string json(const Report &, size_t limit = 64u << 20);
[[nodiscard]] Report read(std::string_view document, size_t limit = 64u << 20);
[[nodiscard]] std::string html(const Report &);
} // namespace didpix::apps::benchmark
