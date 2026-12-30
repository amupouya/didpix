#include <didpix/apps/inference/run.hpp>
#include <algorithm>
#include <didpix/predict/tiles.hpp>

namespace didpix::apps::inference {

size_t run(const predict::Worker &w, std::span<const Job> jobs, const Delivery &deliver,
           predict::Budget budget, std::stop_token stop) {
    if (!deliver || !budget.items) {
        throw std::invalid_argument("Invalid batch sink or capacity");
    }
    auto profile = std::make_shared<const predict::Profile>(w.profile());
    auto prepare = [&](std::vector<predict::Request> &batch, size_t first, size_t count) {
        batch.clear();
        for (const auto &job : jobs.subspan(first, count)) {
            batch.push_back({first + batch.size() + 1,
                             {job.key.source, job.key.revision},
                             job.pixels,
                             job.tile,
                             job.crop});
        }
    };
    auto receive = [&](size_t first, predict::Execution &&output) {
        std::vector<Key> keys;
        keys.reserve(output.images.size());
        for (const auto &job : jobs.subspan(first, output.images.size())) {
            keys.push_back(job.key);
        }
        deliver({profile, std::move(keys), std::move(output.images), timing(output),
                 std::move(output.trace)});
    };
    return predict::dispatch(w, jobs.size(), prepare, receive, budget, stop);
}

Batch restore(predict::Profile profile, const ann::Schema &schema, std::vector<Key> keys,
              std::vector<predict::Prediction> results, Timing stages, size_t limit,
              std::stop_token stop) {
    auto &r = profile.recipe;
    if (keys.empty() || keys.size() != results.size()) {
        throw std::invalid_argument("Inconsistent saved batch");
    }
    if (keys.size() > limit) {
        throw std::length_error("Saved batch limit");
    }
    (void)stages.work();
    predict::validate(profile, schema);
    bool ordered = true;
    for (size_t i = 0; i < keys.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Restore cancelled");
        }
        const auto &p = results[i];
        const auto origin = p.path.origin();
        const auto support = p.support();
        ordered = ordered && (!i || results[i - 1].id < p.id);
        if (keys[i].source != origin.source || keys[i].revision != origin.revision ||
            p.path.output().width != r.size.width || p.path.output().height != r.size.height) {
            throw std::invalid_argument("Stale or repeated prediction");
        }
        if (p.regions.size() > limit) {
            throw std::length_error("Saved detection limit");
        }
        limit -= p.regions.size();
        for (const auto &item : p.regions) {
            if (stop.stop_requested()) {
                throw std::runtime_error("Restore cancelled");
            }
            auto score = profile.classes.resolve(item.score.channel, item.score.value);
            const auto &b = item.bounds;
            if (!score || score->label != item.score.label || item.origin != origin ||
                item.tile != p.tile ||
                !(support.x1 <= b.x1 && b.x1 < b.x2 && b.x2 <= support.x2 && support.y1 <= b.y1 &&
                  b.y1 < b.y2 && b.y2 <= support.y2)) {
                throw std::invalid_argument("Invalid saved detection");
            }
        }
    }
    if (!ordered) {
        std::vector<uint64_t> ids;
        ids.reserve(results.size());
        for (const auto &p : results) {
            ids.push_back(p.id);
        }
        std::ranges::sort(ids);
        if (std::ranges::adjacent_find(ids) != ids.end()) {
            throw std::invalid_argument("Stale or repeated prediction");
        }
    }
    return {std::make_shared<const predict::Profile>(std::move(profile)), std::move(keys),
            std::move(results), stages};
}

} // namespace didpix::apps::inference
