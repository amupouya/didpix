#pragma once

/// @file
/// @brief Read visible TIFF blocks and prepare one reversible edit across mask seams.

#include <didpix/apps/annotator/brush.hpp>
#include <didpix/ann/revision.hpp>
#include <didpix/media/tiff.hpp>
#include <functional>

namespace didpix::apps::annotator {

/// Deliver nonoverlapping pieces of the chosen stored page (including
/// host-selected preview levels). The pixel borrow expires on return.
using Draw = std::function<void(media::Rect, img::View)>;
[[nodiscard]] std::size_t stream(media::Tiff &image, std::size_t page, media::Rect window,
                                 std::size_t max_blocks, std::size_t scratch, const Draw &draw,
                                 std::stop_token stop = {});
/// Trace only the visible slice, stitching boundaries across adjacent tiles.
[[nodiscard]] geo::Polys overlay(const mask::Tiles &layer, mask::Window window,
                                 mask::TileBudget budget, std::size_t vertices,
                                 std::stop_token stop = {});
/// Prepare one immutable gesture. Publication and undo use ann::Revisions.
[[nodiscard]] std::shared_ptr<const ann::Edit> paint(const ann::Document &document,
                                                     ann::Batch batch, ann::ObjectId owner,
                                                     std::span<const mask::Cell> path, Brush brush,
                                                     mask::Ink action, mask::TileBudget budget,
                                                     std::stop_token stop = {});

} // namespace didpix::apps::annotator
