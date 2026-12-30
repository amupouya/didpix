#include <didpix/apps/inference/tiles.hpp>
#include <algorithm>
#include <iterator>

namespace didpix::apps::inference {
std::vector<Job> tiles(Key key, img::View image, Grid grid) {
    const predict::Windows plan(image.cols(), image.rows(), grid);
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
    Mosaic result{};
    result.key = key;
    result.profile = std::make_shared<const predict::Profile>(w.profile());
    auto collect = [&](size_t total, std::span<const predict::Request> requests,
                       predict::Execution &&batch) {
        if (result.windows.empty()) {
            result.windows.reserve(total);
            result.batches.reserve(1 + (total - 1) / budget.items);
        }
        for (const auto &request : requests) {
            result.windows.push_back(*request.crop);
        }
        result.batches.push_back(timing(batch));
        for (auto &p : batch.images) {
            if (p.regions.size() > policy.nms.max_candidates - result.regions.size()) {
                throw std::length_error("Mosaic candidate limit");
            }
            std::ranges::move(p.regions, std::back_inserter(result.regions));
        }
    };
    predict::dispatch_tiles(w, {key.source, key.revision}, image, grid, collect, budget, stop);
    result.decision = tune(*result.profile, result.regions, std::move(policy), stop);
    return result;
}
} // namespace didpix::apps::inference
