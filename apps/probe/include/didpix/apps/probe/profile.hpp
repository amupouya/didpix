#pragma once

/// @file
/// @brief Freeze observed input behavior as a bounded versioned calibration archive.

#include <didpix/apps/probe/capture.hpp>

namespace didpix::apps::probe {

class Profile {
public:
    [[nodiscard]] tensor::View source() const &;
    tensor::View source() const && = delete;
    [[nodiscard]] tensor::View reference() const &;
    tensor::View reference() const && = delete;

    [[nodiscard]] uint64_t revision() const noexcept { return revision_; }

    [[nodiscard]] tensor::Tolerance tolerance() const noexcept { return tolerance_; }

private:
    friend Profile restore(std::span<const std::byte>, media::Limits);
    Profile(tensor::Tensor source, tensor::Tensor reference, uint64_t revision,
            tensor::Tolerance tolerance, bool source_bf16, bool reference_bf16);
    tensor::Tensor source_, reference_;
    uint64_t revision_;
    tensor::Tolerance tolerance_;
    bool source_bf16_, reference_bf16_;
};

/// Archive the accepted calibration input and the actual tensor. The profile
/// contains both payloads and is intended for local use under host control.
[[nodiscard]] media::Bytes freeze(tensor::View source, Capture reference, uint64_t revision,
                                  tensor::Tolerance tolerance = {}, media::Limits limits = {});
[[nodiscard]] Profile restore(std::span<const std::byte> bytes, media::Limits limits = {});

} // namespace didpix::apps::probe
