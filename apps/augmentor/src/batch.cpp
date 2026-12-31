#include <didpix/apps/augmentor/batch.hpp>

namespace didpix::apps::augmentor {

namespace {

using Receive = std::function<void(const Variation &)>;

// A caller either consumes borrowed variations immediately or takes ownership
// of one bounded page. Both routes use the same draws and label evidence.
std::vector<Product> visit(const Recipe &recipe, std::span<const Input> inputs,
                           std::span<const Seed> seeds, ann::SchemaVersion schema,
                           const ann::Policy &policy, Budget budget, size_t remaining,
                           const Receive &receive) {
    std::vector<Product> products;
    if (schema != policy.schema()) {
        throw std::invalid_argument("Invalid policy schema");
    }
    if (!seeds.empty() && inputs.size() > budget.variations / seeds.size()) {
        throw std::length_error("Too many variations");
    }
    auto stop = budget.labels.stop;
    if (stop.stop_requested()) {
        throw data::Cancelled();
    }
    if (seeds.empty()) {
        return {};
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
            std::optional<tensor::Tensor> pixels;
            if (!receive) {
                const auto spec = replay.output();
                pixels.emplace(spec.dtype,
                               tensor::Shape{size_t(spec.height), size_t(spec.width),
                                             size_t(img::channels(spec.format))},
                               remaining);
            }
            auto image =
                pixels ? workspace.render_into(replay, input.original,
                                               {pixels->write(), replay.output().format}, stop)
                       : workspace.render(replay, input.original, stop);
            auto evidence =
                labels(image, input.labels, input.skeleton, budget.labels, budget.events);
            auto assessment = assess(evidence, schema, policy, {.stop = stop});
            if (receive) {
                receive({index++, input, replay, image, evidence, assessment});
            } else {
                remaining -= image.pixels.bytes().size();
                products.push_back({std::move(replay), std::move(*pixels), std::move(image.maps),
                                    std::move(evidence), std::move(assessment)});
            }
        }
    }
    return products;
}
} // namespace

void batch(const Recipe &recipe, std::span<const Input> inputs, std::span<const Seed> seeds,
           ann::SchemaVersion schema, const ann::Policy &policy,
           const std::function<void(const Variation &)> &receive, Budget budget) {
    if (!receive) {
        throw std::invalid_argument("Missing variation sink");
    }
    visit(recipe, inputs, seeds, schema, policy, budget, 0, receive);
}

std::vector<Product> collect(const Recipe &recipe, std::span<const Input> inputs,
                             std::span<const Seed> seeds, ann::SchemaVersion schema,
                             const ann::Policy &policy, size_t retained_bytes, Budget budget) {
    return visit(recipe, inputs, seeds, schema, policy, budget, retained_bytes, {});
}

} // namespace didpix::apps::augmentor
