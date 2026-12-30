#include <didpix/apps/probe/spatial.hpp>
#include <didpix/tensor/slice.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::probe {

namespace {
void check(double t) {
    if (!std::isfinite(t) || t < 0) {
        throw std::invalid_argument("Invalid spatial tolerance");
    }
}
} // namespace

std::optional<double> depth_scale(std::span<const double> source, std::span<const double> observed,
                                  double relative, std::stop_token stop) {
    check(relative);
    if (source.size() != observed.size()) {
        throw std::invalid_argument("Depth count mismatch");
    }
    double low = 0, high = 0;
    long double xx = 0, xy = 0;
    for (size_t i = 0; i < source.size(); ++i) {
        if (i % 4096 == 0) {
            tensor::checkpoint(stop);
        }
        double x = source[i], y = observed[i];
        if (!x && !y) {
            continue;
        }
        if (!std::isfinite(x) || !std::isfinite(y) || x <= 0 || y <= 0) {
            return {};
        }
        low = low ? std::min(low, x) : x;
        high = std::max(high, x);
        xx += static_cast<long double>(x) * x;
        xy += static_cast<long double>(x) * y;
    }
    if (low == high) {
        return {};
    }
    double k = double(xy / xx);
    if (!std::isfinite(k) || k <= 0) {
        return {};
    }
    for (size_t i = 0; i < source.size(); ++i) {
        if (i % 4096 == 0) {
            tensor::checkpoint(stop);
        }
        if (std::abs(k * source[i] - observed[i]) > relative * observed[i]) {
            return {};
        }
    }
    return k;
}

std::vector<Projection> projections(const geo::Camera &camera, double height,
                                    std::span<const Landmark> pairs, double tolerance,
                                    std::stop_token stop) {
    check(tolerance);
    if (!std::isfinite(height) || height <= 0) {
        throw std::invalid_argument("Invalid viewport");
    }
    std::vector<Projection> out;
    for (bool flip : {false, true}) {
        for (double shift : {-.5, 0., .5}) {
            out.push_back({flip, shift});
        }
    }
    for (auto &p : pairs) {
        tensor::checkpoint(stop);
        auto pixel = camera.project(p.point);
        if (!pixel || !std::isfinite(p.pixel.x) || !std::isfinite(p.pixel.y)) {
            return {};
        }
        std::erase_if(out, [&](Projection h) {
            double y = h.flip_y ? height - 1 - pixel->y : pixel->y;
            return std::hypot(pixel->x + h.shift - p.pixel.x, y + h.shift - p.pixel.y) > tolerance;
        });
        if (out.empty()) {
            break;
        }
    }
    return out;
}

std::vector<std::vector<size_t>> features(Capture a, Capture b, tensor::Tolerance t, size_t limit,
                                          std::stop_token stop) {
    validate(a);
    validate(b);
    auto &x = a.values.layout(), &y = b.values.layout();
    if (x.rank() != 2 || y.rank() != 2 || x.shape()[0] != y.shape()[0]) {
        throw std::invalid_argument("Expected corresponding point rows");
    }
    if (x.shape()[1] > limit || y.shape()[1] > limit) {
        throw std::length_error("Feature limit");
    }
    std::vector<std::vector<size_t>> out(y.shape()[1]);
    std::vector<tensor::View> columns;
    columns.reserve(x.shape()[1]);
    for (size_t i = 0; i < x.shape()[1]; ++i) {
        columns.push_back(a.values.rebind(tensor::select(x, 1, i)));
    }
    for (size_t j = 0; j < out.size(); ++j) {
        auto actual = b.values.rebind(tensor::select(y, 1, j));
        for (size_t i = 0; i < columns.size(); ++i) {
            auto d = tensor::compare(actual, columns[i], t, stop);
            if (!d.mismatches && d.finite_pairs == d.count) {
                out[j].push_back(i);
            }
        }
    }
    return out;
}

std::vector<Indexing> indexing(const geo::Grid3 &grid, std::span<const Voxel> pairs,
                               std::stop_token stop) {
    std::vector<Indexing> out;
    std::array order{0, 1, 2};
    do {
        for (unsigned base : {0u, 1u}) {
            out.push_back({order, base});
        }
    } while (std::next_permutation(order.begin(), order.end()));
    auto s = grid.shape();
    std::array<uint64_t, 3> dims{s.x, s.y, s.z};
    for (auto &p : pairs) {
        tensor::checkpoint(stop);
        auto c = grid.locate(p.point);
        if (!c) {
            return {};
        }
        std::array<uint64_t, 3> v{c->x, c->y, c->z};
        std::erase_if(out, [&](const Indexing &h) {
            auto [i, j, k] = h.fastest_first;
            return h.base + v[i] + dims[i] * (v[j] + dims[j] * v[k]) != p.index;
        });
        if (out.empty()) {
            break;
        }
    }
    return out;
}

} // namespace didpix::apps::probe
