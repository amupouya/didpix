#pragma once

/// @file
/// @brief Publish version-pinned model suggestions without making review decisions.

#include <didpix/ann/proposal.hpp>
#include <didpix/predict/score.hpp>
#include <didpix/predict/map.hpp>

namespace didpix::predict {
/// The adapter supplies a persistent payload key and the full canonical
/// bytes of the geometry or task output. Row and tile identify its origin.
struct Evidence {
    uint64_t id, payload, tile;
    size_t row;
    Score score;
    std::string bytes;
};

struct Suggestion {
    ann::Proposal proposal;
    uint64_t tile;
    size_t row;
    Score score;
    /// Present only for a typed region delivery. Opaque evidence requires external resolution.
    std::shared_ptr<const Region> region = {};
};

struct Suggestions {
    std::vector<Suggestion> items;
    std::vector<uint64_t> repeated;
};

/// Compare the complete request against the live context even for an
/// empty delivery. Pin class and channel in the rejection identity.
[[nodiscard]] Suggestions suggest(const ann::Context &request, const ann::Context &current,
                                  const Classes &classes, std::span<const Evidence> evidence,
                                  const ann::Rejections &rejected, size_t max_bytes = 1u << 26,
                                  std::stop_token stop = {});

struct FrameRef {
    uint64_t source, revision, ordinal;
    std::optional<int64_t> pts = {};
};

/// Verify an imported typed handle against the frame, score, row and canonical identity.
/// Opaque evidence has no recoverable geometry. The returned reference borrows item.
[[nodiscard]] const Region &resolve_region(const Suggestion &item, FrameRef frame,
                                           std::stop_token stop = {});
const Region &resolve_region(const Suggestion &&, FrameRef, std::stop_token = {}) = delete;

struct RegionId {
    size_t index;
    uint64_t proposal, payload;
};

/// Bind source-space regions in selection order. The returned payloads outlive the rows.
/// Canonical identity includes the frame and exact outline, including all holes.
[[nodiscard]] Suggestions
suggest_regions(const ann::Context &request, const ann::Context &current, const Classes &classes,
                FrameRef frame, std::span<const Region> rows, std::span<const size_t> selected,
                std::span<const RegionId> ids, const ann::Rejections &rejected,
                size_t max_bytes = 1u << 26, std::stop_token stop = {});
} // namespace didpix::predict
