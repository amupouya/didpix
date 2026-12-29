#pragma once

/// @file
/// @brief Sparse classification, point, pixel and voxel confusion with source evidence.

#include <didpix/eval/metric.hpp>

#include <map>
#include <vector>
#include <stop_token>

namespace didpix::eval {
/// Missing prediction means abstention. Ignore is a reference policy.
struct Observation {
    Id sample, element, truth;
    std::optional<Id> prediction;
    bool ignore = false;
};

struct Confusion {
    size_t samples = 0, observed = 0, ignored = 0;
    std::map<std::pair<Id, std::optional<Id>>, uint64_t> cells;
    std::map<Id, Counts> classes;
    Counts micro;
    Metric accuracy, macro_f1, mean_iou;
    /// First mismatches in input order. Counts always cover the entire input.
    std::vector<Observation> errors;
    size_t omitted = 0;
};

/// Each row represents one aligned element. Repeated rows count separately.
[[nodiscard]] Confusion confusion(std::span<const Observation> rows, size_t max_errors = 4096,
                                  std::stop_token stop = {});
} // namespace didpix::eval
