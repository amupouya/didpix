#include <didpix/apps/playground/preview.hpp>

namespace didpix::apps::playground {

namespace {

Result render(const Recipe &recipe, Original input, pipe::Rect request, bool approximate,
              size_t limit, std::stop_token stop, pipe::Preview &region, Spec &full) {
    // Preflight without allocating full-frame pixels. Plan the actual support
    // under the caller's budget once the output coordinates are known.
    Plan plan(recipe, describe(input.image), SIZE_MAX);
    full = plan.output();
    pipe::Descriptor support{0, {0, 1}, {}};
    bool geometry = false;
    for (auto &stage : plan.stages()) {
        if (stage.halo > SIZE_MAX - support.halo) {
            throw std::overflow_error("Preview halo overflow");
        }
        support.halo += stage.halo;
        support.global |= stage.global;
        geometry |= std::holds_alternative<Warp>(recipe.steps()[stage.index].operation);
    }
    // A window in warped output need not be a window at the same input
    // coordinates. Keep the original sampling grid and crop only after replay.
    region = pipe::preview(support, full.width, full.height, request, 1, approximate && !geometry);
    auto [x, y, w, h] = region.support;
    if (geometry || (w == size_t(full.width) && h == size_t(full.height))) {
        if (plan.bytes() > limit) {
            throw std::length_error("Full preview support exceeds budget");
        }
        return run(plan, input, {}, stop);
    }
    auto roi = input.image.roi(x, y, w, h);
    return run(Plan(recipe, describe(roi), limit), {input.ref, roi}, {}, stop);
}

} // namespace

Preview::Preview(const Recipe &recipe, Original original, pipe::Rect requested, bool approximate,
                 size_t limit, std::stop_token stop)
    : region_{}, input_(describe(original.image)), full_{},
      tile_(render(recipe, original, requested, approximate, limit, stop, region_, full_)) {}

tensor::View region(const Result &result, pipe::Rect rect) {
    auto spec = result.spec();
    auto [x, y, w, h] = rect;
    if (!w || !h || w > size_t(spec.width) || h > size_t(spec.height) || x > spec.width - w ||
        y > spec.height - h) {
        throw std::out_of_range("Output region outside result");
    }
    auto data = result.view();
    auto shape = data.layout().shape();
    auto stride = data.layout().strides();
    auto row = spec.axes == img::Axes::chw ? 1 : 0;
    shape[row] = h;
    shape[row + 1] = w;
    auto offset = y * stride[row] + x * stride[row + 1];
    return data.rebind(tensor::Layout(std::move(shape), std::move(stride), offset));
}

tensor::View Preview::view() const & {
    auto rect = region_.requested;
    rect.x -= region_.support.x;
    rect.y -= region_.support.y;
    return playground::region(tile_, rect);
}

} // namespace didpix::apps::playground
