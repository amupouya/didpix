#include <didpix/scene/cloud.hpp>
#include <didpix/buf/size.hpp>
#include <algorithm>
#include <array>
#include <tuple>

namespace didpix::scene {

namespace {

template <class Emit>
Counts visit(std::span<const Sweep> sweeps, const geo::Grid3 *region, Emit emit,
             const std::stop_token &stop) {
    tensor::checkpoint(stop);
    Counts c;
    std::size_t total = 0;

    // Validate every sweep against the common frame and scene before delivering a mixed batch.
    for (const auto &s : sweeps) {
        if (s.pose.target() != sweeps.front().pose.target() ||
            s.attributes.get().source().scene != sweeps.front().attributes.get().source().scene ||
            s.points.size() != s.attributes.get().size()) {
            throw std::invalid_argument("Incompatible point sweep");
        }
        total = buf::add(total, s.points.size());
        geo::check_presence(s.valid, s.points.size());
        geo::check_presence(s.selected, s.points.size());
    }
    for (std::size_t i = 0; i < sweeps.size(); ++i) {
        const auto &s = sweeps[i];
        for (std::size_t j = 0; j < s.points.size(); ++j) {
            if ((j & 4095u) == 0) {
                tensor::checkpoint(stop);
            }
            const bool keep = geo::present(s.selected, j);
            if (!geo::present(s.valid, j)) {
                ++c.missing;
                continue;
            }
            if (!geo::finite(s.points[j])) {
                ++c.nonfinite;
                continue;
            }
            if (!keep) {
                ++c.filtered;
                continue;
            }
            const auto p = s.pose.apply(s.points[j]);
            std::uint64_t key = 0;
            if (region) {
                auto cell = region->locate(p);
                if (!cell) {
                    ++c.outside;
                    continue;
                }
                key = region->linear(*cell);
            }
            emit(Point{p, s.attributes.get().ref(j), i, j, key});
            ++c.kept;
        }
    }
    tensor::checkpoint(stop);
    return c;
}

} // namespace

Counts scan(std::span<const Sweep> sweeps, const geo::Grid3 *region,
            const std::function<void(std::span<const Point>)> &emit, const std::stop_token &stop) {
    if (!emit) {
        throw std::invalid_argument("Missing point sink");
    }
    std::array<Point, 256> block;
    std::size_t n = 0;
    auto counts = visit(
        sweeps, region,
        [&](Point p) {
            block[n++] = p;
            if (n == block.size()) {
                emit(block);
                n = 0;
                tensor::checkpoint(stop);
            }
        },
        stop);
    if (n) {
        emit(std::span(block).first(n));
    }
    return counts;
}

Preview::Preview(std::span<const Sweep> sweeps, geo::Grid3 grid, std::size_t limit,
                 const std::stop_token &stop)
    : grid_(grid) {
    counts_ = visit(
        sweeps, &grid_,
        [&](Point p) {
            if (points_.size() == limit) {
                throw std::length_error("Preview point budget exceeded");
            }
            if (points_.size() == points_.capacity()) {
                const auto n = points_.size();
                points_.reserve(n + std::min(limit - n, std::max<std::size_t>(n, 1)));
            }
            points_.push_back(p);
        },
        stop);
    std::ranges::sort(points_, {}, [](const Point &p) {
        return std::tuple(p.voxel, p.ref.source.sensor, p.ref.source.sample, p.ref.index, p.sweep,
                          p.row);
    });
    tensor::checkpoint(stop);
    for (std::size_t i = 0; i < points_.size(); ++i) {
        if ((i & 4095u) == 0) {
            tensor::checkpoint(stop);
        }
        if (!i || points_[i - 1].voxel != points_[i].voxel) {
            groups_.push_back(i);
        }
    }
}

geo::Cell Preview::cell(std::size_t group) const {
    return grid_.cell(points_[groups_.at(group)].voxel);
}

std::span<const Point> Preview::members(std::size_t group) const & {
    const auto start = groups_.at(group);
    const auto end = group + 1 < groups_.size() ? groups_[group + 1] : points_.size();
    return std::span(points_).subspan(start, end - start);
}

mask::Labels Preview::clusters(mask::Connectivity connectivity, mask::LabelBudget budget,
                               const std::stop_token &stop) const {
    const auto shape = grid_.shape();
    mask::Builder builder({shape.x, shape.y, shape.z}, budget.runs);
    for (std::size_t i = 0; i < size(); ++i) {
        if ((i & 4095u) == 0) {
            mask::checkpoint(stop);
        }
        const auto p = cell(i);
        builder.append({p.z, p.y, p.x, p.x + 1});
    }
    return {std::move(builder).finish(), connectivity, budget, stop};
}

} // namespace didpix::scene
