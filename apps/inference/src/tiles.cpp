#include <didpix/apps/inference/tiles.hpp>
#include "dispatch.hpp"
#include <algorithm>
#include <iterator>

namespace didpix::apps::inference {
namespace {
size_t count(int extent, int size, int overlap) {
    if (size <= 0 || overlap < 0 || overlap >= size) {
        throw std::invalid_argument("Invalid tile stride");
    }
    return size >= extent ? 1 : 2 + size_t(extent - size - 1) / (size - overlap);
}

// The materialized job API and bounded runner share the same last-edge
// anchoring rule, including grids larger than the original frame.
class Windows {
public:
    Windows(const img::View &image, Grid grid)
        : right_(image.cols()), bottom_(image.rows()), grid_(grid),
          nx_(count(right_, grid.width, grid.overlap_x)),
          ny_(count(bottom_, grid.height, grid.overlap_y)) {
        if (nx_ > grid.limit / ny_) {
            throw std::length_error("Tile budget");
        }
        grid_.width = std::min(right_, grid.width);
        grid_.height = std::min(bottom_, grid.height);
    }

    size_t size() const { return nx_ * ny_; }

    predict::Window operator[](size_t i) const {
        const auto x = i % nx_, y = i / nx_;
        const auto left =
            x + 1 == nx_ ? right_ - grid_.width : int(x * (grid_.width - grid_.overlap_x));
        const auto top =
            y + 1 == ny_ ? bottom_ - grid_.height : int(y * (grid_.height - grid_.overlap_y));
        return {left, top, grid_.width, grid_.height};
    }

private:
    int right_, bottom_;
    Grid grid_;
    size_t nx_, ny_;
};
} // namespace

std::vector<Job> tiles(Key key, img::View image, Grid grid) {
    const Windows plan(image, grid);
    std::vector<Job> jobs;
    jobs.reserve(plan.size());
    for (size_t i = 0; i < plan.size(); ++i) {
        jobs.push_back({key, image, i + 1, plan[i]});
    }
    return jobs;
}

Mosaic tiled(const predict::Worker &w, Key key, img::View image, Grid grid, Policy policy,
             predict::Budget budget, std::stop_token stop) {
    if (budget.capture || policy.nms.seams_only) {
        throw std::invalid_argument("Tiled runs require global NMS and no raw capture");
    }
    const Windows plan(image, grid);
    Mosaic result{};
    result.key = key;
    result.profile = std::make_shared<const predict::Profile>(w.profile());
    result.windows.reserve(plan.size());
    auto prepare = [&](std::vector<predict::Request> &batch, size_t first, size_t count) {
        // A mosaic borrows one image. Reuse its view descriptors across
        // every dispatch and submit only the active prefix of the tail.
        if (batch.empty()) {
            batch.assign(count, predict::Request{0, {key.source, key.revision}, image});
        }
        for (size_t i = 0; i < count; ++i) {
            const auto index = first + i;
            result.windows.push_back(plan[index]);
            batch[i].id = batch[i].tile = index + 1;
            batch[i].crop = result.windows.back();
        }
    };
    auto collect = [&](size_t, predict::Execution &&batch) {
        result.batches.push_back(timing(batch));
        for (auto &p : batch.images) {
            if (p.regions.size() > policy.nms.max_candidates - result.regions.size()) {
                throw std::length_error("Mosaic candidate limit");
            }
            std::ranges::move(p.regions, std::back_inserter(result.regions));
        }
    };
    const auto done = detail::dispatch(w, plan.size(), prepare, collect, budget, stop);
    if (done != plan.size() || stop.stop_requested()) {
        throw std::runtime_error("Incomplete tile coverage");
    }
    result.decision = tune(*result.profile, result.regions, std::move(policy), stop);
    return result;
}
} // namespace didpix::apps::inference
