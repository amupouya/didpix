#include <didpix/predict/prompt.hpp>
#include <didpix/geo/warp.hpp>

#include <stdexcept>

namespace didpix::predict {
namespace {
geo::XYXY bounds(geo::Extent2 s) {
    return {0, 0, double(s.width), double(s.height)};
}

geo::XYXY map_box(geo::XYXY box, const pipe::Path &path) {
    if (!geo::contains(bounds(path.input()), box)) {
        throw std::invalid_argument("Prompt outside image");
    }
    for (const auto &step : path.steps()) {
        const auto &p = step.placement;
        if (p.source && !geo::contains(*p.source, box)) {
            throw std::invalid_argument("Cropped prompt");
        }
        auto result = geo::warp(p.map, box);
        if (!result.axis_aligned ||
            !geo::contains(p.target.value_or(bounds(p.output)), result.envelope)) {
            throw std::invalid_argument("Unrepresentable box prompt");
        }
        box = result.envelope;
    }
    return box;
}
} // namespace

Guidance guide(const Prompt &p, const pipe::Path &path, Supports caps) {
    if (p.clicks.empty() && !p.box && !p.mask && p.text.empty()) {
        throw std::invalid_argument("Empty prompt");
    }
    if ((!caps.clicks && !p.clicks.empty()) || (!caps.box && p.box) || (!caps.mask && p.mask) ||
        (!caps.text && !p.text.empty()) || p.text.find('\0') != std::string::npos) {
        throw std::invalid_argument("Unsupported prompt");
    }
    if (p.clicks.size() > caps.max_clicks || p.text.size() > caps.max_text_bytes) {
        throw std::length_error("Prompt limit");
    }
    if (p.mask && p.mask->shape() != mask::Shape{path.input().width, path.input().height}) {
        throw std::invalid_argument("Refinement mask shape mismatch");
    }
    Guidance out{path.origin(), {}, {}, p.text, p.mask};
    out.clicks.reserve(p.clicks.size());
    for (auto c : p.clicks) {
        auto point = path.forward(c.point);
        if (!point) {
            throw std::invalid_argument("Click outside model support");
        }
        out.clicks.push_back({*point, c.positive});
    }
    if (p.box) {
        out.box = map_box(*p.box, path);
    }
    return out;
}

void Embedding::replace(Key key, std::shared_ptr<const tensor::Tensor> data) {
    if (!data || key.encoder.empty() || key.profile.empty()) {
        throw std::invalid_argument("Incomplete embedding identity");
    }
    if (data->read().flat().size() > limit_) {
        throw std::length_error("Embedding limit");
    }
    key_ = std::move(key);
    data_ = std::move(data);
}

std::shared_ptr<const tensor::Tensor> Embedding::lookup(const Key &key) const {
    return key == key_ ? data_ : nullptr;
}
} // namespace didpix::predict
