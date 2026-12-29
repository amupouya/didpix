#pragma once

/// @file
/// @brief Publish version-pinned model suggestions without making review decisions.

#include <didpix/ann/proposal.hpp>
#include <didpix/predict/score.hpp>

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
} // namespace didpix::predict
