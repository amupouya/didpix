#include <didpix/apps/inference/run.hpp>
#include <algorithm>
#include <set>

namespace didpix::apps::inference {

size_t run(const predict::Worker &w, std::span<const Job> jobs, const Delivery &deliver,
           predict::Budget budget, std::stop_token stop) {
    if (!deliver || !budget.items) {
        throw std::invalid_argument("Invalid batch sink or capacity");
    }
    auto profile = std::make_shared<const predict::Profile>(w.profile());
    std::vector<predict::Request> requests;
    requests.reserve(std::min(jobs.size(), budget.items));
    size_t done = 0;
    while (done < jobs.size() && !stop.stop_requested()) {
        requests.clear();
        std::vector<Key> keys;
        const auto count = std::min(budget.items, jobs.size() - done);
        keys.reserve(count);
        for (auto &job : jobs.subspan(done, count)) {
            keys.push_back(job.key);
            requests.push_back({done + keys.size(),
                                {job.key.source, job.key.revision},
                                job.pixels,
                                job.tile,
                                job.crop});
        }
        auto output = predict::run(w, requests, budget, stop);
        deliver({profile, std::move(keys), std::move(output.images), timing(output),
                 std::move(output.trace)});
        done += count;
    }
    return done;
}

Batch restore(predict::Profile profile, const ann::Schema &schema, std::vector<Key> keys,
              std::vector<predict::Prediction> results, Timing stages, size_t limit,
              std::stop_token stop) {
    auto &r = profile.recipe;
    const auto &runtime = profile.runtime;
    if (keys.empty() || keys.size() != results.size() || keys.size() > limit || r.digest.empty() ||
        r.digest != runtime.digest || r.files != runtime.files ||
        !runtime.roles.contains(r.output.name) ||
        runtime.roles.at(r.output.name) != r.output.role || r.output.name != r.detector.name ||
        r.output.role != r.detector.role ||
        r.output.axes != (r.detector.transposed ? "BFN" : "BNF") ||
        r.input.axes != (r.packing.axes == img::Axes::chw ? "NCHW" : "NHWC") ||
        schema.version() != profile.classes.version()) {
        throw std::invalid_argument("Inconsistent saved batch");
    }
    (void)stages.work();
    profile.classes = predict::Classes(schema, r.channels, r.activation);
    std::set<uint64_t> ids;
    for (size_t i = 0; i < keys.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Restore cancelled");
        }
        const auto &p = results[i];
        const auto origin = p.path.origin();
        const auto size = p.path.input();
        if (!ids.insert(p.id).second || keys[i].source != origin.source ||
            keys[i].revision != origin.revision || p.path.output().width != r.size.width ||
            p.path.output().height != r.size.height) {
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
                !(0 <= b.x1 && b.x1 < b.x2 && b.x2 <= size.width && 0 <= b.y1 && b.y1 < b.y2 &&
                  b.y2 <= size.height)) {
                throw std::invalid_argument("Invalid saved detection");
            }
        }
    }
    return {std::make_shared<const predict::Profile>(std::move(profile)), std::move(keys),
            std::move(results), stages};
}

} // namespace didpix::apps::inference
