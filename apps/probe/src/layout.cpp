#include <didpix/apps/probe/layout.hpp>
#include <algorithm>

namespace didpix::apps::probe {

std::vector<Layout> layouts(Capture c) {
    validate(c);
    auto &s = c.values.layout().shape();
    if (s.size() == 2) {
        return {{Axes::hw, s[1], s[0], 1, 1}};
    }
    if (s.size() != 3 && s.size() != 4) {
        return {};
    }
    std::vector<Layout> choices;
    const bool batch = s.size() == 4;
    auto b = batch ? s[0] : 1;
    auto color = [](size_t n) { return n == 1 || n == 3 || n == 4; };
    if (color(s.back())) {
        choices.push_back({batch ? Axes::nhwc : Axes::hwc, s[batch + 1], s[batch], s.back(), b});
    }
    if (color(s[batch])) {
        choices.push_back(
            {batch ? Axes::nchw : Axes::chw, s[batch + 2], s[batch + 1], s[batch], b});
    }
    return choices;
}

tensor::View image(Capture c, Axes axes, size_t item) {
    auto options = layouts(c);
    auto it = std::ranges::find(options, axes, &Layout::axes);
    if (it == options.end()) {
        throw std::invalid_argument("Incompatible axes");
    }
    if (item >= it->batch) {
        throw std::out_of_range("Unknown batch item");
    }
    auto layout = c.values.layout();
    if (axes == Axes::hw) {
        layout = tensor::expand(layout, 2);
    }
    if (axes == Axes::nchw || axes == Axes::nhwc) {
        layout = tensor::select(layout, 0, item);
    }
    if (axes == Axes::chw || axes == Axes::nchw) {
        layout = tensor::permute(layout, std::array<std::ptrdiff_t, 3>{1, 2, 0});
    }
    return c.values.rebind(std::move(layout));
}

} // namespace didpix::apps::probe
