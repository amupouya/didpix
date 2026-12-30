#include <didpix/apps/augmentor/synthetic.hpp>

namespace didpix::apps::augmentor {

namespace {
void require_synthetic(Destination dest) {
    if (dest != Destination::diagnostic && dest != Destination::training) {
        throw std::invalid_argument("Synthetic cases cannot enter a real holdout");
    }
}
} // namespace

Synthetic pattern(img::Writable dest, Destination destination) {
    require_synthetic(destination);
    img::calibration(dest);
    Synthetic result{destination, {}, {}, {}};
    for (double y : {0., dest.rows() - 1.}) {
        for (double x : {0., dest.cols() - 1.}) {
            result.marks.push_back({{result.marks.size(), {x, y, x + 1, y + 1}}, 1});
        }
    }
    return result;
}

Synthetic occlude(Original input, img::Writable dest, std::span<const Target> targets,
                  Occlusion patch, Destination destination, data::Limits limits) {
    require_synthetic(destination);
    limits.check(targets.size());
    limits.emit(targets.size());
    auto [x, y, w, h] = patch.window;
    auto cols = unsigned(input.pixels.cols()), rows = unsigned(input.pixels.rows());
    if (!w || !h || w > cols || h > rows || x > cols - w || y > rows - h) {
        throw std::invalid_argument("Occlusion outside source");
    }
    size_t bytes = 0;
    limits.charge(bytes, h, sizeof(mask::Run));
    limits.charge(bytes, targets.size(), sizeof(Mark));
    geo::XYXY box{double(x), double(y), double(x + w), double(y + h)};
    Synthetic result{destination, input.ref, patch, {}};
    result.marks.reserve(targets.size());
    for (auto &target : targets) {
        limits.check();
        auto check = geo::validate(target.box, geo::XYXY{0, 0, double(cols), double(rows)});
        if (!check.in_bounds.value_or(false)) {
            throw std::invalid_argument("Expected in-frame target");
        }
        result.marks.push_back({target, 1 - geo::clip(target.box, box).visibility});
    }
    std::vector<mask::Run> runs;
    runs.reserve(h);
    for (unsigned row = y; row < y + h; ++row) {
        if ((row & 4095) == 0) {
            limits.check();
        }
        runs.push_back({0, row, x, x + w});
    }
    mask::Runs area({cols, rows}, std::move(runs));
    (void)pipe::occlude(input.pixels, dest, area, {patch.color}, limits.stop);
    return result;
}

} // namespace didpix::apps::augmentor
