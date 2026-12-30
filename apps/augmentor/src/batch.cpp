#include <didpix/apps/augmentor/batch.hpp>

namespace didpix::apps::augmentor {

void batch(const Recipe &recipe, std::span<const Input> inputs, std::span<const Seed> seeds,
           ann::SchemaVersion schema, const ann::Policy &policy,
           const std::function<void(const Variation &)> &receive, Budget budget) {
    if (!receive || schema != policy.schema()) {
        throw std::invalid_argument("Invalid sink or policy schema");
    }
    if (!seeds.empty() && inputs.size() > budget.variations / seeds.size()) {
        throw std::length_error("Too many variations");
    }
    auto stop = budget.labels.stop;
    if (stop.stop_requested()) {
        throw data::Cancelled();
    }
    if (seeds.empty()) {
        return;
    }
    Workspace workspace(budget.workspace);
    size_t index = 0;
    for (auto &input : inputs) {
        auto source = input.original.source();
        for (auto seed : seeds) {
            if (stop.stop_requested()) {
                throw data::Cancelled();
            }
            Replay replay(Sample(recipe, source, seed, stop), source);
            auto image = workspace.render(replay, input.original, stop);
            auto evidence =
                labels(image, input.labels, input.skeleton, budget.labels, budget.events);
            auto assessment = assess(evidence, schema, policy, {.stop = stop});
            receive({index++, input, replay, image, evidence, assessment});
        }
    }
}

} // namespace didpix::apps::augmentor
