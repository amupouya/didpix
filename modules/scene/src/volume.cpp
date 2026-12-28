#include <didpix/scene/volume.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/buf/size.hpp>
#include <didpix/mask/ops.hpp>
#include <didpix/tensor/slice.hpp>
#include <didpix/tensor/cast.hpp>
#include <algorithm>
#include <cmath>
#include <utility>

namespace didpix::scene {

Volume::Volume(Source source, geo::Frame frame, geo::Grid3 grid, std::optional<tensor::View> values,
               std::optional<Occupancy> occupancy)
    : source_(source), frame_(frame), grid_(grid), values_(std::move(values)),
      occupancy_(std::move(occupancy)) {
    (void)geo::Pose(frame, frame);
    const auto s = grid.shape();
    if (!values_ && !occupancy_) {
        throw std::invalid_argument("Volume needs values or occupancy");
    }
    if (values_) {
        const auto &shape = values_->layout().shape();
        if ((shape.size() != 3 && shape.size() != 4) || shape[0] != s.z || shape[1] != s.y ||
            shape[2] != s.x || (shape.size() == 4 && !shape[3])) {
            throw std::invalid_argument("Volume shape mismatch");
        }
    }
    if (occupancy_) {
        const auto &o = *occupancy_;
        const mask::Shape shape{s.x, s.y, s.z};
        if (o.known.shape() != shape || o.occupied.shape() != shape ||
            mask::tally(o.occupied, o.known).left_only) {
            throw std::invalid_argument("Occupied voxels must be a subset of known cells");
        }
    }
}

State Volume::state(geo::Cell p) const {
    (void)grid_.linear(p);
    mask::Cell cell{p.x, p.y, p.z};
    if (!occupancy_ || !occupancy_->known.occupied(cell)) {
        return State::unknown;
    }
    return occupancy_->occupied.occupied(cell) ? State::occupied : State::free;
}

Section Volume::section(geo::Axis axis, std::uint32_t index) const {
    Section result{grid_.section(axis, index), {}};
    if (values_) {
        const int dim = axis == geo::Axis::x ? 2 : axis == geo::Axis::y ? 1 : 0;
        result.values = values_->rebind(tensor::select(values_->layout(), dim, index));
    }
    return result;
}

void Volume::states(geo::Axis axis, std::uint32_t index, std::span<State> out,
                    const std::stop_token &stop) const {
    const auto plane = grid_.section(axis, index);
    if (out.size() != buf::mul(plane.width, plane.height)) {
        throw std::invalid_argument("Wrong section output length");
    }
    if (values_) {
        buf::disjoint(out, values_->footprint());
    }
    if (occupancy_) {
        buf::disjoint(out, occupancy_->known.spans());
        buf::disjoint(out, occupancy_->occupied.spans());
    }
    mask::checkpoint(stop);
    std::ranges::fill(out, State::unknown);
    if (!occupancy_) {
        return;
    }
    auto w = mask::full(occupancy_->known.shape());
    switch (axis) {
    case geo::Axis::x:
        w.begin.x = index;
        w.end.x = index + 1;
        break;
    case geo::Axis::y:
        w.begin.y = index;
        w.end.y = index + 1;
        break;
    case geo::Axis::z:
        w.begin.z = index;
        w.end.z = index + 1;
        break;
    }
    auto expand = [&](const mask::Runs &runs, State value) {
        mask::scan(
            runs, w,
            [&](mask::Run r) {
                const auto row = axis == geo::Axis::z ? r.y : r.z;
                const auto col = axis == geo::Axis::x ? r.y : r.x0;
                std::fill_n(out.data() + std::size_t(row) * plane.width + col, r.x1 - r.x0, value);
            },
            stop);
    };
    expand(occupancy_->known, State::free);
    expand(occupancy_->occupied, State::occupied);
}

namespace {

struct Bracket {
    std::uint32_t index;
    double fraction;
};

Bracket bracket(double p, std::uint32_t size) {
    double t = std::clamp(p - .5, 0., double(size - 1));
    const auto lo = static_cast<std::uint32_t>(t);
    return {lo, t - lo};
}

// Only visit corners with nonzero weight. At a cell center an unknown
// neighbor cannot invalidate the exact sample or trigger a boundary read.
template <class Read>
std::optional<double> interpolate(geo::Point3 local, geo::Cell s, const Read &value) {
    const auto x = bracket(local.x, s.x), y = bracket(local.y, s.y), z = bracket(local.z, s.z);
    double sum = 0;
    for (unsigned k = 0; k <= (z.fraction > 0); ++k) {
        for (unsigned j = 0; j <= (y.fraction > 0); ++j) {
            for (unsigned i = 0; i <= (x.fraction > 0); ++i) {
                const auto v = value({x.index + i, y.index + j, z.index + k});
                if (!v) {
                    return {};
                }
                sum += *v * (i ? x.fraction : 1 - x.fraction) * (j ? y.fraction : 1 - y.fraction) *
                       (k ? z.fraction : 1 - z.fraction);
            }
        }
    }
    return sum;
}

} // namespace

void Volume::sample(std::span<const geo::Point3> points, std::size_t channel, Sampling method,
                    std::span<std::optional<double>> out, const std::stop_token &stop) const {
    if (!values_ || method > Sampling::linear) {
        throw std::invalid_argument("Missing volume or invalid sampling method");
    }
    buf::check_batch(points, out);
    buf::disjoint(values_->footprint(), out);
    if (occupancy_) {
        buf::disjoint(occupancy_->known.spans(), out);
        buf::disjoint(occupancy_->occupied.spans(), out);
    }
    const auto &layout = values_->layout();
    const auto &strides = layout.strides();
    if (channel >= (layout.rank() == 4 ? layout.shape()[3] : 1)) {
        throw std::out_of_range("Unknown volume channel");
    }
    const auto start = layout.origin() + (layout.rank() == 4 ? channel * strides[3] : 0);
    const auto s = grid_.shape();
    tensor::checkpoint(stop);
    tensor::visit(values_->dtype(), [&]<class T>() {
        auto value = [&](geo::Cell p) -> std::optional<double> {
            if (occupancy_ && !occupancy_->known.occupied({p.x, p.y, p.z})) {
                return {};
            }
            const auto slot = start + p.z * strides[0] + p.y * strides[1] + p.x * strides[2];
            const auto v =
                static_cast<double>(tensor::load<T>(values_->storage().data() + slot * sizeof(T)));
            if (!std::isfinite(v)) {
                return {};
            }
            return v;
        };
        for (std::size_t i = 0; i < points.size(); ++i) {
            if ((i & 4095u) == 0) {
                tensor::checkpoint(stop);
            }
            const auto cell = grid_.locate(points[i]);
            if (!cell) {
                out[i].reset();
            } else if (method == Sampling::nearest) {
                out[i] = value(*cell);
            } else {
                out[i] = interpolate(grid_.local(points[i]), s, value);
            }
        }
    });
}

} // namespace didpix::scene
