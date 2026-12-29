#include <didpix/scene/depth.hpp>
#include <didpix/tensor/cast.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/buf/size.hpp>
#include <algorithm>
#include <cmath>
#include <limits>

namespace didpix::scene {

namespace {

using tensor::DType;

mask::Shape dimensions(const Depth &d) {
    const auto &shape = d.raw.layout().shape();
    constexpr auto max = std::numeric_limits<std::uint32_t>::max();
    if (shape.size() != 2 || !shape[0] || !shape[1] || shape[0] > max || shape[1] > max) {
        throw std::invalid_argument("Invalid depth dimensions");
    }

    // Tensor axes are height then width. The validity mask uses x before y and must describe
    // the same samples.
    const mask::Shape size{static_cast<std::uint32_t>(shape[1]),
                           static_cast<std::uint32_t>(shape[0])};
    if (d.valid && mask::shape(*d.valid) != size) {
        throw std::invalid_argument("Depth validity mismatch");
    }
    if (d.confidence && d.confidence->shape() != std::array<std::size_t, 2>{shape[0], shape[1]}) {
        throw std::invalid_argument("Depth confidence mismatch");
    }
    switch (d.raw.dtype()) {
    case DType::u8:
    case DType::u16:
    case DType::i16:
    case DType::i32:
    case DType::f16:
    case DType::f32:
    case DType::f64:
        break;
    default:
        throw std::invalid_argument("Invalid depth encoding");
    }
    if (auto m = std::get_if<Metric>(&d.model)) {
        (void)geo::metric_depth(1, m->meters_per_unit);
    }
    if (auto s = std::get_if<Disparity>(&d.model)) {
        if (!(s->pixels_per_unit > 0 && std::isfinite(s->pixels_per_unit))) {
            throw std::invalid_argument("Invalid disparity unit");
        }
        (void)geo::depth_from_disparity(0, s->focal_px, s->baseline_m);
    }
    return size;
}

void calibrated(const Depth &d, mask::Shape size, const Optics &optics) {
    if (std::holds_alternative<Relative>(d.model) || optics.size.width != size.width ||
        optics.size.height != size.height) {
        throw std::invalid_argument("Expected calibrated metric depth");
    }
}

template <class T>
void check(const Depth &d, std::span<T> out, std::uint64_t n) {
    if (out.size() != n) {
        throw std::invalid_argument("Depth output size mismatch");
    }
    buf::disjoint(d.raw.footprint(), out);
    if (d.confidence) {
        buf::disjoint(d.confidence->footprint(), out);
    }
    if (d.valid) {
        buf::disjoint(d.valid->footprint(), out);
    }
}

template <class Emit>
void visit(const Depth &d, mask::Window w, const std::stop_token &stop, Emit emit) {
    tensor::checkpoint(stop);
    const auto &layout = d.raw.layout();
    auto sy = layout.strides()[0], sx = layout.strides()[1];
    const auto *metric = std::get_if<Metric>(&d.model);
    const auto *stereo = std::get_if<Disparity>(&d.model);
    tensor::visit(d.raw.dtype(), [&]<class T>() {
        std::size_t i = 0;
        for (auto y = w.begin.y; y < w.end.y; ++y) {
            std::size_t slot = layout.origin() + y * sy + w.begin.x * sx;
            for (auto x = w.begin.x; x < w.end.x; ++x, slot += sx, ++i) {
                if ((i & 4095u) == 0) {
                    tensor::checkpoint(stop);
                }
                const double raw =
                    static_cast<double>(tensor::load<T>(d.raw.storage().data() + slot * sizeof(T)));
                const bool ok = (!d.valid || mask::occupied(*d.valid, {x, y})) &&
                                std::isfinite(raw) && ((!metric && !stereo) || raw > 0);
                Reading r{raw, ok, {}, {}};
                if (d.confidence) {
                    float value = d.confidence->at({y, x});
                    if (!(value >= 0 && value <= 1)) {
                        throw std::invalid_argument("Invalid confidence");
                    }
                    r.confidence = value;
                }
                if (ok && metric) {
                    r.meters = geo::metric_depth(raw, metric->meters_per_unit);
                }
                if (ok && stereo) {
                    const double px = raw * stereo->pixels_per_unit;
                    if (!std::isfinite(px) || !px) {
                        throw std::range_error("Disparity out of range");
                    }
                    r.meters = geo::depth_from_disparity(px, stereo->focal_px, stereo->baseline_m);
                }
                emit(i, geo::Point2{double(x), double(y)}, r);
            }
        }
    });
}

std::uint64_t region_size(mask::Shape shape, mask::Window w) {
    const auto area = mask::extent(shape, w);
    if (area.depth != 1) {
        throw std::invalid_argument("Expected a single depth plane");
    }
    return mask::cells(area);
}

} // namespace

void read_depth(const Depth &d, mask::Window w, std::span<Reading> out,
                const std::stop_token &stop) {
    check(d, out, region_size(dimensions(d), w));
    visit(d, w, stop, [&](std::size_t i, geo::Point2, const Reading &r) { out[i] = r; });
}

void unproject(const Depth &d, mask::Window w, const Optics &optics,
               std::span<std::optional<geo::Point3>> out, const std::stop_token &stop) {
    auto shape = dimensions(d);
    calibrated(d, shape, optics);
    check(d, out, region_size(shape, w));
    visit(d, w, stop, [&](std::size_t i, geo::Point2 p, const Reading &r) {
        if (r.meters) {
            out[i] = optics.camera.back_project(p, *r.meters);
        } else {
            out[i].reset();
        }
    });
}

void depth_error(std::span<const Reading> actual, std::span<const Reading> expected,
                 std::span<std::optional<double>> out) {
    buf::check_batch(actual, out);
    buf::check_batch(expected, out);
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (actual[i].meters && expected[i].meters) {
            out[i] = *actual[i].meters - *expected[i].meters;
        } else {
            out[i].reset();
        }
    }
}

Registration register_depth(const Depth &d, const Optics &from, const geo::Pose &pose,
                            const Optics &to, std::span<std::optional<Registered>> out,
                            const std::stop_token &stop) {
    auto shape = dimensions(d);
    calibrated(d, shape, from);
    for (auto f : {pose.source(), pose.target()}) {
        if (f.meters_per_unit != 1 || f.hand != geo::Hand::right) {
            throw std::invalid_argument("Expected metric camera frames");
        }
    }
    if (!to.size.width || !to.size.height) {
        throw std::invalid_argument("Invalid target extent");
    }
    check(d, out, buf::mul(to.size.width, to.size.height));
    tensor::checkpoint(stop);
    std::ranges::fill(out, std::nullopt);
    Registration stats;
    visit(d, mask::full(shape), stop, [&](std::size_t i, geo::Point2 p, const Reading &r) {
        if (!r.meters) {
            ++stats.missing;
            return;
        }
        const auto local = pose.apply(from.camera.back_project(p, *r.meters));
        if (local.z <= 0) {
            ++stats.behind;
            return;
        }
        const auto pixel = to.camera.project(local);
        if (!pixel || pixel->x < -.5 || pixel->y < -.5 || pixel->x >= to.size.width - .5 ||
            pixel->y >= to.size.height - .5) {
            ++stats.outside;
            return;
        }
        auto &cell = out[static_cast<std::size_t>(pixel->y + .5) * to.size.width +
                         static_cast<std::size_t>(pixel->x + .5)];
        if (cell) {
            ++stats.occluded;
            if (cell->z_m <= local.z) {
                return;
            }
        } else {
            ++stats.visible;
        }
        cell = Registered{local.z, i, r.confidence};
    });
    return stats;
}

} // namespace didpix::scene
