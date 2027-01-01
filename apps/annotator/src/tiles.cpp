#include <didpix/apps/annotator/tiles.hpp>
#include <didpix/apps/annotator/labels.hpp>
#include <didpix/raster/contours.hpp>
#include <algorithm>
#include <limits>

namespace didpix::apps::annotator {

size_t stream(media::Tiff &image, size_t page, media::Rect w, size_t max_blocks, size_t scratch,
              const Draw &draw, std::stop_token stop) {
    mask::checkpoint(stop);
    if (!draw) {
        throw std::invalid_argument("Missing viewport callback");
    }
    return image.visit(page, w, max_blocks, scratch, [&](media::Rect r, img::View pixels) {
        mask::checkpoint(stop);
        draw(r, pixels);
        mask::checkpoint(stop);
    });
}

geo::Polys overlay(const mask::Tiles &layer, mask::Window window, mask::TileBudget budget,
                   size_t vertices, std::stop_token stop) {
    auto runs = std::min<size_t>(budget.runs, std::numeric_limits<std::uint32_t>::max());
    return raster::contours(layer, window,
                            {static_cast<std::uint32_t>(runs), vertices, budget.tiles}, stop);
}

std::shared_ptr<const ann::Edit> paint(const ann::Document &document, ann::Batch batch,
                                       ann::ObjectId owner, std::span<const mask::Cell> path,
                                       Brush brush, mask::Ink action, mask::TileBudget budget,
                                       std::stop_token stop) {
    if (batch.head != document.head()) {
        throw ann::Conflict("Stale brush gesture");
    }
    check_policy(document, batch);
    auto runs = stroke(document.mask(owner).shape(), path, brush, stop);
    return std::make_shared<const ann::Edit>(
        document.paint(std::move(batch), owner, runs, action, budget, stop));
}

} // namespace didpix::apps::annotator
