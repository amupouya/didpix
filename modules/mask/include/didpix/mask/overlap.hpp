#pragma once

/// @file
/// @brief Pairwise and block overlap scores for binary grids.

#include <didpix/mask/tiles.hpp>
#include <optional>

namespace didpix::mask {

/// Exact cell counts. Both ratios are undefined when the union is empty.
struct Overlap {
    std::uint64_t left, right, intersection, united;
    std::optional<double> iou, dice;
    bool operator==(const Overlap &) const = default;
};

/// Compare equal logical shapes, independent of strides or run layout.
[[nodiscard]] Overlap overlap(const Dense &a, const Dense &b, const std::stop_token &stop = {});

/// Compute intersection and union directly from ordered foreground spans.
[[nodiscard]] Overlap overlap(const Runs &a, const Runs &b, const std::stop_token &stop = {});

/// For different partitions the workspace caps apply separately to each
/// right-hand window covering one populated left tile. Equal partitions
/// compare local runs directly with no window workspace.
[[nodiscard]] Overlap overlap(const Tiles &a, const Tiles &b, TileBudget workspace,
                              const std::stop_token &stop = {});

/// Disjoint caller output, aligned to input order. Discard output following
/// a row error. No function allocates a Cartesian score matrix.
void overlap(std::span<const Runs> a, std::span<const Runs> b, std::span<Overlap> out,
             const std::stop_token &stop = {});

/// Score each candidate against one reference, preserving candidate order.
void overlap(const Runs &reference, std::span<const Runs> candidates, std::span<Overlap> out,
             const std::stop_token &stop = {});

/// Indices into the left and right input collections, respectively.
struct Pair {
    std::size_t left, right;
};

/// Only selected pairs are required to have matching shapes. Keep duplicates.
void overlap_pairs(std::span<const Runs> a, std::span<const Runs> b, std::span<const Pair> pairs,
                   std::span<Overlap> out, const std::stop_token &stop = {});

/// Explicit Cartesian block in left-major order.
void overlap_block(std::span<const Runs> a, std::span<const Runs> b, std::span<Overlap> out,
                   const std::stop_token &stop = {});

} // namespace didpix::mask
