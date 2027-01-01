#pragma once

/// @file
/// @brief Stage a local YOLO selection and verify its labels and identity sidecars.

#include <didpix/apps/converter/batch.hpp>
#include <filesystem>

namespace didpix::apps::converter {

/// Create a new staging directory under a trusted, existing parent after preflight.
/// The host must provide exclusive access and discard the directory on any failure.
/// Paths are relative to labels/ and identity/. Only the host publishes a verified set.
/// options.bytes caps combined file bytes. Batch::bytes counts label bytes as in run().
[[nodiscard]] Batch run_local(std::span<const Plan> plans, std::span<const Request> manifest,
                              const Mapping &mapping, const std::filesystem::path &directory,
                              const BatchOptions &options = {});

/// Stage labels under the same safety and byte limits as run_local. Replace
/// per-image sidecars with one ordered identity.v1.jsonl in the staging root.
/// A failed manifest readback throws before any label can be attributed.
[[nodiscard]] Batch run_manifest(std::span<const Plan> plans, std::span<const Request> manifest,
                                 const Mapping &mapping, const std::filesystem::path &directory,
                                 const BatchOptions &options = {});

/// Reopen the complete identity file and compare with the ordered selection.
/// Label files are checked separately by run_manifest during staging.
[[nodiscard]] bool verify_manifest(const std::filesystem::path &directory,
                                   std::span<const Plan> plans, std::stop_token stop = {});

/// Reopen both files. A noncanonical or modified sidecar fails identity
/// before any label is attributed to an object. File errors propagate.
[[nodiscard]] Verification verify_local(const std::filesystem::path &directory, const Plan &plan,
                                        const Mapping &mapping, double tolerance = 0,
                                        const fmt::yolo_txt::Limits &limits = {});

} // namespace didpix::apps::converter
