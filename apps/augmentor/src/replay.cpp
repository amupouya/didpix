#include <didpix/apps/augmentor/replay.hpp>

namespace didpix::apps::augmentor {

namespace {
Effect effect(Uniform u, double value) {
    switch (u.parameter) {
    case Parameter::sigma:
        return {pipe::Blur{u.kernel, value}};
    case Parameter::sharpness:
        return {pipe::Sharpen{u.kernel, value}};
    case Parameter::threshold:
        return {pipe::Threshold{img::Threshold::fixed, value}};
    case Parameter::saturation:
        return {pipe::Saturation{value}};
    }
    throw std::invalid_argument("Unknown sampled parameter");
}

Step materialize(const Stage &stage, const pipe::Resolved &row) {
    auto index = std::get<std::uint64_t>(row.draws.at(1).value);
    auto &t = stage.options.at(index).transform;
    if (auto w = std::get_if<Warp>(&t)) {
        return {stage.id, *w};
    }
    if (auto e = std::get_if<Effect>(&t)) {
        return {stage.id, *e};
    }
    if (auto u = std::get_if<Uniform>(&t)) {
        return {stage.id, effect(*u, std::get<double>(row.draws.at(2).value))};
    }
    auto c = std::get<pipe::CropChoice>(row.draws.at(2).value).window.value();
    return {stage.id, Warp{pipe::Crop{int(c.x), int(c.y)}, int(c.width), int(c.height)}};
}
} // namespace

Replay::Replay(Sample sample, Source current) : sample_(std::move(sample)), output_(current) {
    if (sample_.source() != current) {
        throw std::invalid_argument("Stale source revision or incompatible layout");
    }
    auto rows = sample_.record().choices();
    steps_.reserve(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].skipped) {
            continue;
        }
        auto &step = steps_.emplace_back(materialize(sample_.recipe().stages()[i], rows[i]));
        if (auto w = std::get_if<Warp>(&step.operation)) {
            output_.width = w->width;
            output_.height = w->height;
        } else if (auto target = std::get<Effect>(step.operation).target) {
            output_.format = *target;
        }
    }
}

} // namespace didpix::apps::augmentor
