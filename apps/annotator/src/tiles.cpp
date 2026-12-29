#include <didpix/apps/annotator/tiles.hpp>
#include <didpix/apps/annotator/labels.hpp>
#include <didpix/raster/contours.hpp>
#include <algorithm>
#include <limits>

namespace didpix::apps::annotator {

size_t stream(media::Tiff &image, size_t page, media::Rect w, size_t max_blocks, size_t scratch,
              const Draw &draw, std::stop_token stop) {
    mask::checkpoint(stop);
    auto p = image.page(page);
    if (!draw || !w.width || !w.height || w.x >= p.width || w.y >= p.height ||
        w.width > p.width - w.x || w.height > p.height - w.y) {
        throw std::invalid_argument("Invalid viewport");
    }
    auto right = w.x + w.width, bottom = w.y + w.height;
    size_t cols = (right - 1) / p.block_width - w.x / p.block_width + 1;
    size_t rows = (bottom - 1) / p.block_height - w.y / p.block_height + 1;
    if (rows > max_blocks / cols) {
        throw std::length_error("Visible block limit exceeded");
    }
    for (auto y = w.y; y < bottom;) {
        auto h = std::min(bottom - y, p.block_height - y % p.block_height);
        for (auto x = w.x; x < right;) {
            mask::checkpoint(stop);
            auto width = std::min(right - x, p.block_width - x % p.block_width);
            media::Rect tile{x, y, width, h};
            auto result = image.read(page, tile, scratch);
            draw(tile, {result.pixels.read(), p.color});
            x += width;
        }
        y += h;
    }
    mask::checkpoint(stop);
    return rows * cols;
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
