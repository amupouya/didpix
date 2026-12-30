#include <didpix/apps/inference/tiles.hpp>
#include <algorithm>
#include <iterator>

namespace didpix::apps::inference {

namespace {
size_t count(int extent, int size, int overlap) {
    if (size <= 0 || overlap < 0 || overlap >= size) {
        throw std::invalid_argument("Invalid tile stride");
    }
    if (size >= extent) {
        return 1;
    }
    return 2 + size_t(extent - size - 1) / (size - overlap);
}
} // namespace

std::vector<Job> tiles(Key key, img::View image, Grid grid) {
    const auto nx = count(image.cols(), grid.width, grid.overlap_x);
    const auto ny = count(image.rows(), grid.height, grid.overlap_y);
    if (nx > grid.limit / ny) {
        throw std::length_error("Tile budget");
    }
    const auto w = std::min(image.cols(), grid.width), h = std::min(image.rows(), grid.height);
    std::vector<Job> jobs;
    jobs.reserve(nx * ny);
    for (size_t y = 0; y < ny; ++y) {
        for (size_t x = 0; x < nx; ++x) {
            const auto left = x + 1 == nx ? image.cols() - w : int(x * (w - grid.overlap_x));
            const auto top = y + 1 == ny ? image.rows() - h : int(y * (h - grid.overlap_y));
            jobs.push_back({key, image, jobs.size() + 1, predict::Window{left, top, w, h}});
        }
    }
    return jobs;
}

Mosaic tiled(const predict::Worker &w, Key key, img::View image, Grid grid, Policy policy,
             predict::Budget budget, std::stop_token stop) {
    if (budget.capture || policy.nms.seams_only) {
        throw std::invalid_argument("Tiled runs require global NMS and no raw capture");
    }
    auto jobs = tiles(key, image, grid);
    Mosaic result{};
    result.key = key;
    result.windows.reserve(jobs.size());
    for (const auto &job : jobs) {
        result.windows.push_back(*job.crop);
    }
    auto collect = [&](Batch &&batch) {
        result.profile = batch.profile;
        result.batches.push_back(batch.stages);
        for (auto &p : batch.predictions) {
            if (p.regions.size() > policy.nms.max_candidates - result.regions.size()) {
                throw std::length_error("Mosaic candidate limit");
            }
            std::ranges::move(p.regions, std::back_inserter(result.regions));
        }
    };
    if (run(w, jobs, collect, budget, stop) != jobs.size() || stop.stop_requested()) {
        throw std::runtime_error("Incomplete tile coverage");
    }
    result.decision = tune(*result.profile, result.regions, std::move(policy), stop);
    return result;
}

} // namespace didpix::apps::inference
