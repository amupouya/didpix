#include <didpix/predict/segment.hpp>
#include <didpix/mask/dense.hpp>

#include <cmath>
#include <stdexcept>

namespace didpix::predict {
namespace {
mask::Runs scan(mask::Shape shape, mask::Window window, size_t limit, std::stop_token stop,
                auto &&foreground) {
    mask::Builder dst(shape, limit);
    auto [a, b] = window;
    if (!mask::cells(mask::extent(shape, window))) {
        return std::move(dst).finish();
    }
    for (auto z = a.z; z < b.z; ++z) {
        for (auto y = a.y; y < b.y; ++y) {
            mask::checkpoint(stop);
            auto start = b.x;
            for (auto x = a.x; x < b.x; ++x) {
                if (foreground(x, y, z)) {
                    if (start == b.x) {
                        start = x;
                    }
                } else if (start != b.x) {
                    dst.append({z, y, start, x});
                    start = b.x;
                }
            }
            if (start != b.x) {
                dst.append({z, y, start, b.x});
            }
        }
    }
    return std::move(dst).finish();
}

mask::Runs threshold(mask::Shape shape, Cut cut, std::stop_token stop, auto &&value) {
    (void)probability(cut.threshold, Activation::probability);
    (void)probability(0, cut.activation);
    size_t i = 0;
    return scan(shape, mask::full(shape), cut.max_runs, stop, [&](auto, auto, auto) {
        return probability(value(i++), cut.activation) >= cut.threshold;
    });
}
} // namespace

mask::Runs segment(std::span<const float> values, mask::Shape shape, Cut cut,
                   std::stop_token stop) {
    if (values.size() != mask::cells(shape)) {
        throw std::invalid_argument("Mask shape mismatch");
    }
    return threshold(shape, cut, stop, [&](size_t i) { return values[i]; });
}

mask::Runs instance(Matrix prototypes, std::span<const float> weights, mask::Shape shape, Cut cut,
                    std::stop_token stop) {
    if (prototypes.rows() != mask::cells(shape) || prototypes.fields() != weights.size()) {
        throw std::invalid_argument("Prototype dimensions disagree");
    }
    return threshold(shape, cut, stop, [&](size_t i) {
        double total = 0;
        for (size_t j = 0; j < weights.size(); ++j) {
            total += double(weights[j]) * prototypes.at(i, j);
        }
        return total;
    });
}

mask::Runs restore_mask(const mask::Runs &model, const pipe::Path &path, mask::Window window,
                        size_t max_runs, std::stop_token stop) {
    auto s = model.shape();
    if (s.depth != 1 || !s.width || !s.height) {
        throw std::invalid_argument("Expected a nonempty planar mask");
    }
    const auto in = path.input(), out = path.output();
    if (path.steps().empty() && s.width == in.width && s.height == in.height) {
        // With identical grids every source center selects its own cell.
        // Clip the canonical spans directly, retaining source coordinates.
        mask::Builder result(s, max_runs);
        if (window.begin.x == window.end.x || window.begin.y == window.end.y ||
            window.begin.z == window.end.z) {
            (void)mask::extent(s, window);
        } else {
            mask::scan(model, window, [&](mask::Run run) { result.append(run); }, stop);
        }
        return std::move(result).finish();
    }
    return scan({in.width, in.height}, window, max_runs, stop, [&](auto x, auto y, auto) {
        auto p = path.forward({x + .5, y + .5});
        if (!p) {
            return false;
        }
        auto bin = [](double pos, uint32_t bins, uint32_t size) {
            return static_cast<uint32_t>(std::min(pos / size * bins, double(bins - 1)));
        };
        return model.occupied({bin(p->x, s.width, out.width), bin(p->y, s.height, out.height)});
    });
}
} // namespace didpix::predict
