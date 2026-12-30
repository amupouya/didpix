#include <didpix/apps/augmentor/recipe.hpp>

#include <algorithm>
#include <cmath>

namespace didpix::apps::augmentor {

namespace {
void check(const Uniform &u) {
    if (!std::isfinite(u.low) || !std::isfinite(u.high) || u.low < 0 || u.high < u.low) {
        throw std::invalid_argument("Invalid sampling interval");
    }
    switch (u.parameter) {
    case Parameter::saturation:
        if (u.high <= 16) {
            return;
        }
        break;
    case Parameter::threshold:
        if (u.high <= 255) {
            return;
        }
        break;
    case Parameter::sharpness:
        if (u.high > 64) {
            break;
        }
        [[fallthrough]];
    case Parameter::sigma:
        if (u.kernel > 0 && u.kernel <= 255 && u.kernel % 2) {
            return;
        }
        break;
    }
    throw std::invalid_argument("Invalid effect distribution");
}

void validate(const Transform &t) {
    if (auto u = std::get_if<Uniform>(&t)) {
        check(*u);
    } else if (auto c = std::get_if<Crop>(&t)) {
        if (c->width <= 0 || c->height <= 0 ||
            (c->within &&
             (c->within->width < unsigned(c->width) || c->within->height < unsigned(c->height)))) {
            throw std::invalid_argument("Empty or impossible crop");
        }
    } else if (auto w = std::get_if<Warp>(&t)) {
        if (w->width <= 0 || w->height <= 0 || w->sampling.method > img::Sample::lanczos ||
            w->sampling.border > img::Border::reflect ||
            !std::ranges::all_of(w->sampling.fill, [](double v) { return std::isfinite(v); })) {
            throw std::invalid_argument("Invalid warp");
        }
    } else {
        auto &e = std::get<Effect>(t);
        if (e.target.has_value() != std::holds_alternative<pipe::Color>(e.operation)) {
            throw std::invalid_argument("Only color conversion requires a target");
        }
        if (e.target) {
            (void)img::channels(*e.target);
        }
    }
}
} // namespace

Recipe::Recipe(data::Version version, std::vector<Stage> stages, size_t limit) : version_(version) {
    if (stages.size() > limit) {
        throw std::length_error("Stage budget exceeded");
    }
    std::vector<data::Id> ids;
    ids.reserve(stages.size());
    for (auto &stage : stages) {
        if (!(stage.probability >= 0 && stage.probability <= 1) || stage.options.empty()) {
            throw std::invalid_argument("Missing choices or invalid probability");
        }
        if (stage.options.size() > limit) {
            throw std::length_error("Choice budget exceeded");
        }
        ids.push_back(stage.id);
        bool positive = false;
        for (auto &option : stage.options) {
            validate(option.transform);
            if (!std::isfinite(option.weight) || option.weight < 0) {
                throw std::invalid_argument("Invalid weight");
            }
            positive |= option.weight > 0;
        }
        if (!positive) {
            throw std::invalid_argument("Invalid total weight");
        }
    }
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Duplicate stage identity");
    }
    stages_ = std::make_shared<const std::vector<Stage>>(std::move(stages));
}

} // namespace didpix::apps::augmentor
