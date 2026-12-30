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
        // An active stage adds one choice and at most one transform draw.
        if (active) {
            spec.draws.reserve(3);
            row.draws.reserve(3);
        }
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

namespace {
void require(bool valid) {
    if (!valid) {
        throw std::invalid_argument("Incompatible recorded augmentation choices");
    }
}

void validate_crop(const pipe::CropChoice &choice, Crop c, Source &frame) {
    require(choice.window.has_value() && !choice.fallback && choice.attempts == 1);
    auto r = c.within.value_or(pipe::Window{0, 0, unsigned(frame.width), unsigned(frame.height)});
    auto w = *choice.window;
    require(r.width <= unsigned(frame.width) && r.height <= unsigned(frame.height) &&
            r.x <= unsigned(frame.width) - r.width && r.y <= unsigned(frame.height) - r.height);
    require(w.width == unsigned(c.width) && w.height == unsigned(c.height) && w.x >= r.x &&
            w.y >= r.y && w.x - r.x <= r.width - w.width && w.y - r.y <= r.height - w.height);
    frame.width = c.width;
    frame.height = c.height;
}

// Recording already checked scope, type and completeness against its own key.
// Check the host-supplied key and values against the actual distribution too.
pipe::StageKey validate_stage(const Stage &stage, const pipe::Resolved &row, data::Version version,
                              Source &frame) {
    pipe::StageKey spec{stage.id, {version.id, 1}, version.revision, {{0, pipe::DrawKind::gate}}};
    auto &draws = row.draws;
    require(!draws.empty() && std::holds_alternative<bool>(draws[0].value));
    bool active = std::get<bool>(draws[0].value);
    require(active != row.skipped && (active ? stage.probability > 0 : stage.probability < 1));
    if (!active) {
        return spec;
    }
    spec.draws.push_back({1, pipe::DrawKind::integer});
    require(draws.size() >= 2 && std::holds_alternative<uint64_t>(draws[1].value));
    auto index = std::get<uint64_t>(draws[1].value);
    require(index < stage.options.size() && stage.options[index].weight > 0);
    auto &t = stage.options[index].transform;
    if (auto c = std::get_if<Crop>(&t)) {
        spec.draws.push_back({2, pipe::DrawKind::crop});
        require(draws.size() == 3 && std::holds_alternative<pipe::CropChoice>(draws[2].value));
        validate_crop(std::get<pipe::CropChoice>(draws[2].value), *c, frame);
    } else if (auto u = std::get_if<Uniform>(&t)) {
        spec.draws.push_back({2, pipe::DrawKind::real});
        require(draws.size() == 3 && std::holds_alternative<double>(draws[2].value));
        double x = std::get<double>(draws[2].value);
        require(u->low == u->high ? x == u->low : x >= u->low && x < u->high);
    } else if (auto w = std::get_if<Warp>(&t)) {
        frame.width = w->width;
        frame.height = w->height;
    }
    return spec;
}
} // namespace

Sample::Sample(Recipe recipe, Source source, Seed seed, pipe::Recording saved)
    : recipe_(std::move(recipe)), source_(source), seed_(seed) {
    auto key = context(recipe_, source, seed);
    auto rows = saved.choices();
    require(rows.size() == recipe_.stages().size());
    key.stages.reserve(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        key.stages.push_back(
            validate_stage(recipe_.stages()[i], rows[i], recipe_.version(), source));
    }
    (void)saved.match(key);
    record_ = std::make_shared<const pipe::Recording>(std::move(saved));
}
} // namespace didpix::apps::augmentor
