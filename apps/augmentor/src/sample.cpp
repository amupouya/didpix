#include <didpix/apps/augmentor/sample.hpp>

namespace didpix::apps::augmentor {

namespace {
pipe::CropChoice crop(pipe::Sampler &random, Crop c, unsigned width, unsigned height) {
    auto region = c.within.value_or(pipe::Window{0, 0, width, height});
    if (region.width > width || region.height > height || region.x > width - region.width ||
        region.y > height - region.height) {
        throw std::invalid_argument("Crop region exceeds frame");
    }
    auto result = random.crop(region.width, region.height, c.width, c.height, 1);
    result.window->x += region.x;
    result.window->y += region.y;
    return result;
}

pipe::RunKey context(const Recipe &recipe, Source source, Seed seed) {
    if (source.width <= 0 || source.height <= 0 ||
        (source.dtype != img::DType::u8 && source.dtype != img::DType::u16 &&
         source.dtype != img::DType::f32)) {
        throw std::invalid_argument("Invalid augmentation source");
    }
    auto ref = source.ref;
    pipe::Type type{pipe::Kind::image, "HWC", std::to_string(int(source.dtype)),
                    std::to_string(int(source.format))};
    pipe::InputKey input{
        ref.key.dataset,
        ref.key.id,
        ref.revision,
        {size_t(source.height), size_t(source.width), size_t(img::channels(source.format))},
        type};
    return {recipe.version().revision,
            seed.seed,
            seed.group.value_or(ref.key.id),
            seed.variation,
            seed.group.has_value(),
            0,
            "didpix.augmentor.v1",
            0,
            {input},
            {}};
}
} // namespace

Sample::Sample(Recipe recipe, Source source, Seed seed, std::stop_token stop)
    : recipe_(std::move(recipe)), source_(source), seed_(seed) {
    auto key = context(recipe_, source, seed);
    std::vector<pipe::Resolved> choices;
    choices.reserve(recipe_.stages().size());
    key.stages.reserve(recipe_.stages().size());
    std::vector<double> weights;
    int width = source.width, height = source.height;
    for (auto &stage : recipe_.stages()) {
        if (stop.stop_requested()) {
            throw data::Cancelled();
        }
        auto &spec = key.stages.emplace_back(
            pipe::StageKey{stage.id, {recipe_.version().id, 1}, recipe_.version().revision, {}});
        auto &row = choices.emplace_back(pipe::Resolved{stage.id, false, {}});
        // Keep independent streams so a new alternative cannot shift a later stage.
        auto stream = [&](pipe::Id id) {
            return pipe::Sampler(pipe::scope(key, stage.id, id), {.stop = stop});
        };
        auto add = [&](pipe::Id id, pipe::DrawKind kind, pipe::Choice value) {
            spec.draws.push_back({id, kind});
            row.draws.push_back({pipe::scope(key, stage.id, id), std::move(value)});
        };
        bool active =
            stage.probability == 1 || (stage.probability > 0 && stream(0).gate(stage.probability));
        add(0, pipe::DrawKind::gate, active);
        row.skipped = !active;
        if (!active) {
            continue;
        }
        size_t index = 0;
        if (stage.options.size() > 1) {
            weights.clear();
            for (auto &option : stage.options) {
                weights.push_back(option.weight);
            }
            index = stream(1).choose(weights);
        }
        add(1, pipe::DrawKind::integer, std::uint64_t(index));
        auto &t = stage.options[index].transform;
        if (auto c = std::get_if<Crop>(&t)) {
            auto random = stream(2);
            add(2, pipe::DrawKind::crop, crop(random, *c, width, height));
            width = c->width;
            height = c->height;
        } else if (auto u = std::get_if<Uniform>(&t)) {
            add(2, pipe::DrawKind::real, stream(2).real(u->low, u->high));
        } else if (auto w = std::get_if<Warp>(&t)) {
            width = w->width;
            height = w->height;
        }
    }
    record_ = std::make_shared<const pipe::Recording>(std::move(key), std::move(choices),
                                                      pipe::ReplayLimits{.stop = stop});
}

} // namespace didpix::apps::augmentor
