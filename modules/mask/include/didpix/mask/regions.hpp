#pragma once

/// @file
/// @brief Windowed reads, owned crops and bounded streaming of foreground runs.

#include <didpix/mask/tiles.hpp>
#include <functional>

namespace didpix::mask {

/// Merge tile seams into maximal global intervals. Workspace holds at most
/// max_tiles active sources. Do not mutate the source from a visitor.
void scan(const Tiles &source, Window window, std::size_t max_tiles,
          const std::function<void(Run)> &emit, const std::stop_token &stop = {});

/// A crop owns a snapshot in window-local coordinates. Cap the number
/// of final spans, not the number of tile fragments before merging.
[[nodiscard]] Runs extract(const Dense &source, Window window, std::size_t max_runs,
                           const std::stop_token &stop = {});

/// Return clipped runs translated to the crop origin.
[[nodiscard]] Runs extract(const Runs &source, Window window, std::size_t max_runs,
                           const std::stop_token &stop = {});

/// Express cropped tile data in window-local coordinates.
[[nodiscard]] Runs extract(const Tiles &source, Window window, TileBudget budget,
                           const std::stop_token &stop = {});

/// Write only window-sized output. Workspace is bounded by the active
/// tile limit, independent of the number of runs in the window.
void read(const Tiles &source, Window window, const Writable &output, std::size_t max_tiles,
          const std::stop_token &stop = {});

/// Synchronous delivery of global spans in caller-sized chunks. The chunk
/// expires on return. Do not retain it or overlap scratch with input.
/// A failure never signals successful end of stream.
using ChunkSink = std::function<void(std::span<const Run>)>;

/// Stream clipped, globally positioned spans into reusable scratch space.
void chunks(const Dense &source, Window window, std::span<Run> scratch, const ChunkSink &consume,
            const std::stop_token &stop = {});

/// Deliver clipped runs in global coordinates using the supplied scratch buffer.
void chunks(const Runs &source, Window window, std::span<Run> scratch, const ChunkSink &consume,
            const std::stop_token &stop = {});

/// Merge tile boundaries before delivering globally positioned chunks.
void chunks(const Tiles &source, Window window, std::size_t max_tiles, std::span<Run> scratch,
            const ChunkSink &consume, const std::stop_token &stop = {});

} // namespace didpix::mask
