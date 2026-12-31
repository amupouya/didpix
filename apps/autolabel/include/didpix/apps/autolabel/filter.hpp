#pragma once
/// @file
/// @brief Recoverable selection over retained evidence. No model or media access.
#include <didpix/apps/autolabel/evidence.hpp>
#include <didpix/predict/nms.hpp>

namespace didpix::apps::autolabel {
enum class Recovery { ready, decode, rerun };

struct Filter {
    predict::Cutoffs cutoffs = {};
    size_t top = 1;
    bool changed_interpretation = false;
};

struct Selection {
    Recovery required;
    predict::Filtered rows = {};
};

/// A request for suppressed/discarded rows must surface a recovery requirement.
/// An empty prefilter observation remains a valid complete observation.
[[nodiscard]] Selection select(const Profile &profile, std::span<const predict::Region> rows,
                               size_t recorded_top, const Filter &filter = {},
                               std::stop_token stop = {});

/// Reinterpret a single retained detection matrix using an explicit head and exact source path.
[[nodiscard]] std::vector<predict::Region> decode(const Profile &, predict::Matrix,
                                                  const predict::Head &, const pipe::Path &,
                                                  uint64_t tile = 0, std::stop_token stop = {});
} // namespace didpix::apps::autolabel
