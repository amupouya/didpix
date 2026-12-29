#include <didpix/apps/annotator/brush.hpp>
#include <didpix/mask/ops.hpp>
#include <didpix/raster/fill.hpp>
#include <algorithm>

namespace didpix::apps::annotator {

namespace {

std::uint32_t distance(std::uint32_t a, std::uint32_t b) {
    return std::max(a, b) - std::min(a, b);
}

std::uint32_t interpolate(std::uint32_t a, std::uint32_t b, std::uint64_t step,
                          std::uint64_t count) {
    return (a * (count - step) + b * step + count / 2) / count;
}

} // namespace

mask::Runs stroke(mask::Shape shape, std::span<const mask::Cell> path, Brush brush,
                  std::stop_token stop) {
    if (path.empty() || brush.kind > mask::Brush::sphere) {
        throw std::invalid_argument("Invalid brush path");
    }
    if (!brush.stamps) {
        throw std::length_error("Empty stamp budget");
    }
    auto a = path.front();
    mask::check_cell(shape, a);
    std::vector<mask::Stamp> stamps{{a, brush.radius}};
    for (auto b : path.subspan(1)) {
        mask::checkpoint(stop);
        mask::check_cell(shape, b);
        if (a.z != b.z && brush.kind == mask::Brush::disk) {
            throw std::invalid_argument("Disk changed slice");
        }
        auto count = std::max({distance(a.x, b.x), distance(a.y, b.y), distance(a.z, b.z)});
        if (count > brush.stamps - stamps.size()) {
            throw std::length_error("Stroke exceeds stamp budget");
        }
        for (std::uint64_t i = 1; i <= count; ++i) {
            if ((i & 4095) == 0) {
                mask::checkpoint(stop);
            }
            stamps.push_back({{interpolate(a.x, b.x, i, count), interpolate(a.y, b.y, i, count),
                               interpolate(a.z, b.z, i, count)},
                              brush.radius});
        }
        a = b;
    }
    return mask::brush(shape, stamps, brush.kind, brush.rows, stop);
}

mask::Runs fill(geo::PolyView region, mask::Shape shape, mask::Window window, size_t vertices,
                size_t runs, std::stop_token stop) {
    return raster::Fill(region, shape, vertices, stop).runs(window, runs, stop);
}

Split split(const mask::Runs &layer, mask::Cell seed, mask::Connectivity connectivity,
            mask::LabelBudget budget, std::stop_token stop) {
    mask::Labels labels(layer, connectivity, budget, stop);
    auto id = labels.at(seed);
    if (!id || labels.groups().size() < 2) {
        throw std::invalid_argument("Expected a foreground seed and separate components");
    }
    auto selected = labels.select(id, budget.runs, stop);
    auto remaining = mask::combine(layer, selected, mask::Op::subtract, budget.runs, stop);
    return {std::move(selected), std::move(remaining)};
}

mask::Runs merge(const mask::Runs &a, const mask::Runs &b, size_t runs, std::stop_token stop) {
    return mask::combine(a, b, mask::Op::unite, runs, stop);
}

} // namespace didpix::apps::annotator
