#include <didpix/pipe/map.hpp>
#include <algorithm>
#include <numeric>
#include <system_error>

namespace didpix::pipe {

namespace {

void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

geo::XYXY bounds(geo::Extent2 frame) {
    if (!frame.width || !frame.height) {
        throw std::invalid_argument("Empty coordinate frame");
    }
    return {0, 0, double(frame.width), double(frame.height)};
}

void check_support(const std::optional<geo::XYXY> &support, geo::Extent2 size) {
    const auto frame = bounds(size);
    if (support && !geo::validate(*support, frame).in_bounds.value_or(false)) {
        throw std::invalid_argument("Support outside coordinate frame");
    }
}

bool inside(geo::Point2 point, geo::Extent2 size, const std::optional<geo::XYXY> &support = {}) {
    return geo::contains(support.value_or(bounds(size)), point.x, point.y);
}

} // namespace

std::optional<Tick> follow(Element observation, Tick start, std::span<const TimeLink> path) {
    std::optional<Tick> current = start;
    for (const auto &step : path) {
        if (step.observation != observation || step.source != current) {
            throw std::invalid_argument("Discontinuous temporal path");
        }
        current = step.result;
    }
    return current;
}

Placement crop_map(geo::Extent2 input, geo::Extent2 output, uint32_t left, uint32_t top) {
    if (!output.width || !output.height || output.width > input.width ||
        output.height > input.height || left > input.width - output.width ||
        top > input.height - output.height) {
        throw std::invalid_argument("Crop outside coordinate frame");
    }
    const geo::XYXY window{double(left), double(top), double(left + output.width),
                           double(top + output.height)};
    const bool full = input.width == output.width && input.height == output.height;
    return {input,  output, geo::crop({window.x1, window.y1}),
            window, {},     full ? Loss::none : Loss::crop};
}

Placement padded_map(geo::Extent2 input, geo::Extent2 output, const geo::Padding &placement) {
    (void)bounds(input);
    const auto size = placement.resized;
    if (!size.width || !size.height ||
        uint64_t(placement.left) + size.width + placement.right != output.width ||
        uint64_t(placement.top) + size.height + placement.bottom != output.height) {
        throw std::invalid_argument("Inconsistent padding");
    }
    const geo::XYXY support{double(placement.left), double(placement.top),
                            double(output.width - placement.right),
                            double(output.height - placement.bottom)};
    const bool scaled = input.width != size.width || input.height != size.height;
    return {input, output, placement.map, {}, support, scaled ? Loss::resample : Loss::none};
}

Path::Path(Origin origin, geo::Extent2 frame, std::vector<MapStep> steps, std::stop_token stop)
    : origin_(origin), input_(frame), output_(frame), steps_(std::move(steps)) {
    poll(stop);
    (void)bounds(frame);
    inverse_.reserve(steps_.size());
    for (const auto &step : steps_) {
        poll(stop);
        const auto &placement = step.placement;
        if (output_.width != placement.input.width || output_.height != placement.input.height ||
            placement.loss > Loss::dropout) {
            throw std::invalid_argument("Discontinuous mapping");
        }
        check_support(placement.source, placement.input);
        check_support(placement.target, placement.output);
        if (placement.loss != Loss::none ||
            (placement.source && *placement.source != bounds(placement.input))) {
            lossless_ = false;
        }
        map_ = geo::then(map_, placement.map);
        inverse_.push_back(geo::inverse(placement.map));
        output_ = placement.output;
    }
}

std::optional<geo::Point2> Path::forward(geo::Point2 point) const {
    if (!inside(point, input_)) {
        return {};
    }
    for (const auto &step : steps_) {
        const auto &placement = step.placement;
        if (!inside(point, placement.input, placement.source)) {
            return {};
        }
        auto mapped = geo::map_point(placement.map, point);
        if (!mapped.side || !inside(mapped.point, placement.output, placement.target)) {
            return {};
        }
        point = mapped.point;
    }
    return point;
}

std::optional<geo::Point2> Path::backward(geo::Point2 point) const {
    if (!inside(point, output_)) {
        return {};
    }
    for (size_t i = steps_.size(); i-- > 0;) {
        const auto &placement = steps_[i].placement;
        if (!inside(point, placement.output, placement.target)) {
            return {};
        }
        auto mapped = geo::map_point(inverse_[i], point);
        if (!mapped.side || !inside(mapped.point, placement.input, placement.source)) {
            return {};
        }
        point = mapped.point;
    }
    return point;
}

geo::Pose compose(geo::Frame source, std::span<const PoseStep> steps, std::stop_token stop) {
    poll(stop);
    geo::Pose result(source, source);
    for (const auto &step : steps) {
        poll(stop);
        result = geo::then(result, step.pose);
    }
    return result;
}

Correspondence::Correspondence(std::span<const Contribution> links, size_t limit,
                               std::stop_token stop) {
    poll(stop);
    if (links.size() > limit) {
        throw std::length_error("Too many element links");
    }
    // Sort indices, leaving the caller's records untouched. Original positions
    // break ties so representative contributions keep their declared order.
    std::vector<size_t> order(links.size());
    std::iota(order.begin(), order.end(), size_t{0});
    std::ranges::sort(order, [&](size_t a, size_t b) {
        return links[a].result == links[b].result ? a < b : links[a].result < links[b].result;
    });
    sources_.reserve(links.size());
    for (auto index : order) {
        poll(stop);
        const auto &link = links[index];
        if (groups_.empty() || groups_.back().result != link.result) {
            groups_.push_back({link.result, sources_.size(), 0});
        }
        sources_.push_back(link.source);
        ++groups_.back().count;
    }
}

std::span<const Element> Correspondence::sources(Element result) const & {
    const auto group = std::ranges::lower_bound(groups_, result, {}, &Group::result);
    if (group == groups_.end() || group->result != result) {
        return {};
    }
    return std::span(sources_).subspan(group->first, group->count);
}

} // namespace didpix::pipe
