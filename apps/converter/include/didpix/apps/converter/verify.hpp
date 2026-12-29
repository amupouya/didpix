#pragma once

/// @file
/// @brief Check independently reopened row identities, classes and pixel-space edges.

#include <didpix/apps/converter/plan.hpp>

namespace didpix::apps::converter {

/// A reloaded identity table and a fresh reader for the corresponding label.
struct Artifact {
    Sidecar identity;
    io::Reader labels;
};

struct Verification {
    bool identity = false;
    size_t missing = 0, extra = 0, classes = 0, outside_tolerance = 0;
    double max_pixels = 0;
    std::optional<ann::ObjectKey> worst;
    std::vector<ann::ObjectKey> examples;
    fmt::yolo_txt::Report syntax = {};

    [[nodiscard]] bool passed() const noexcept;
};

/// The tolerance applies to continuous pixel edges only. Wire IDs, sample
/// associations, class assignments and the sidecar remain exact.
[[nodiscard]] Verification verify(const Plan &plan, const Mapping &mapping, const Artifact &actual,
                                  double tolerance = 0, const fmt::yolo_txt::Limits &limits = {});
} // namespace didpix::apps::converter
