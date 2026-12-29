#pragma once

/// @file
/// @brief Bind field decisions to the exact destination and source revisions.

#include <didpix/apps/converter/detect.hpp>

namespace didpix::apps::converter {

/// Only explicitly selected irreversible changes belong in this list.
/// Preserve the original request when transporting decisions between runs.
struct Approval {
    Request request;
    std::vector<fmt::Finding> fields;
};

/// A partial inspection remains blocked even if every visible loss was approved.
/// The report may truncate examples. The detection retains every field.
class Plan {
public:
    explicit Plan(Detection detection, std::optional<Approval> approval = {}, bool complete = true,
                  size_t examples = 32, data::Limits limits = {});

    [[nodiscard]] const Detection &preview() const & noexcept { return detection_; }

    const Detection &preview() const && = delete;

    [[nodiscard]] const fmt::Report &report() const & noexcept { return checked_.report(); }

    const fmt::Report &report() const && = delete;

    [[nodiscard]] bool ready() const noexcept { return checked_.ready(); }

    /// Compare the host's current versions, sample binding and exact path.
    void require(const Request &current) const;

private:
    friend class Writer;
    Detection detection_;
    std::vector<fmt::Finding> decisions_;
    fmt::Plan checked_;

    [[nodiscard]] const fmt::yolo::Export &labels() const noexcept { return detection_.labels_; }
};
} // namespace didpix::apps::converter
