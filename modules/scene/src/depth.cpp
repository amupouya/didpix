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

void calibrated(const Depth &d, mask::Shape size, geo::Extent2 extent) {
    if (std::holds_alternative<Relative>(d.model) || extent.width != size.width ||
        extent.height != size.height) {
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

// A positive integer sample cannot underflow when multiplied by a positive
// representable scale. Bound the largest product once, then stream the row
// without per-sample range checks or assumptions about storage alignment.
template <class Emit>
void metric16(const Depth &d, mask::Window w, double scale, const std::stop_token &stop,
              Emit emit) {
    const auto &layout = d.raw.layout();
    const auto bytes = d.raw.storage();
    std::size_t i = 0;
    for (auto y = w.begin.y; y < w.end.y; ++y) {
        const auto row = layout.origin() + y * layout.strides()[0];
        for (auto x = w.begin.x; x < w.end.x; ++x, ++i) {
            if ((i & 4095u) == 0) {
                tensor::checkpoint(stop);
            }
            const double raw =
                tensor::load<std::uint16_t>(bytes.data() + (row + x) * sizeof(std::uint16_t));
            Reading r{raw, raw != 0, {}, {}};
            if (r.valid) {
                r.meters = raw * scale;
            }
            emit(i, geo::Point2{double(x), double(y)}, r);
        }
    }
}

template <class Emit>
void visit(const Depth &d, mask::Window w, const std::stop_token &stop, Emit emit) {
    tensor::checkpoint(stop);
    const auto &layout = d.raw.layout();
    auto sy = layout.strides()[0], sx = layout.strides()[1];
    const auto *metric = std::get_if<Metric>(&d.model);
    const auto *stereo = std::get_if<Disparity>(&d.model);
    if (metric && !d.valid && !d.confidence && sx == 1 && d.raw.dtype() == DType::u16 &&
        metric->meters_per_unit <= std::numeric_limits<double>::max() / 65536) {
        return metric16(d, w, metric->meters_per_unit, stop, emit);
    }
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

constexpr auto missing = std::numeric_limits<double>::quiet_NaN();

template <class Project>
void project_points(const Depth &d, mask::Window w, geo::Extent2 extent, DepthPoints out,
                    const std::stop_token &stop, Project project) {
    const auto size = dimensions(d);
    calibrated(d, size, extent);
    const auto count = region_size(size, w);
    check(d, out.valid, count);
    check(d, out.xyz, buf::mul(out.valid.size(), 3));
    buf::disjoint(out.xyz, out.valid);
    visit(d, w, stop, [&](std::size_t i, geo::Point2 pixel, const Reading &r) {
        const auto p =
            r.meters ? project(pixel, *r.meters) : geo::Point3{missing, missing, missing};
        out.valid[i] = r.meters.has_value();
        out.xyz[3 * i] = p.x;
        out.xyz[3 * i + 1] = p.y;
        out.xyz[3 * i + 2] = p.z;
    });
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
    calibrated(d, shape, optics.size);
    check(d, out, region_size(shape, w));
    visit(d, w, stop, [&](std::size_t i, geo::Point2 p, const Reading &r) {
        if (r.meters) {
            out[i] = optics.camera.back_project(p, *r.meters);
        } else {
            out[i].reset();
        }
    });
}

void read_depth_into(const Depth &d, mask::Window w, DepthPlanes out, const std::stop_token &stop) {
    const auto n = region_size(dimensions(d), w);
    check(d, out.raw, n);
    check(d, out.valid, n);
    check(d, out.meters, n);
    check(d, out.confidence, n);
    buf::disjoint(out.raw, out.valid);
    buf::disjoint(out.raw, out.meters);
    buf::disjoint(out.raw, out.confidence);
    buf::disjoint(out.valid, out.meters);
    buf::disjoint(out.valid, out.confidence);
    buf::disjoint(out.meters, out.confidence);
    visit(d, w, stop, [&](std::size_t i, geo::Point2, const Reading &r) {
        out.raw[i] = r.raw;
        out.valid[i] = r.valid;
        out.meters[i] = r.meters.value_or(missing);
        out.confidence[i] = r.confidence.value_or(missing);
    });
}

void unproject_into(const Depth &d, mask::Window w, const Optics &optics, DepthPoints out,
                    const std::stop_token &stop) {
    project_points(d, w, optics.size, out, stop, [&](geo::Point2 pixel, double z) {
        return optics.camera.back_project(pixel, z);
    });
}

DepthRays::DepthRays(const Optics &optics, std::size_t max_pixels, const std::stop_token &stop)
    : size_(optics.size) {
    if (!size_.width || !size_.height) {
        throw std::invalid_argument("Empty ray grid");
    }
    const auto n = buf::mul(size_.width, size_.height);
    if (n > max_pixels) {
        throw std::length_error("Ray grid exceeds pixel limit");
    }
    tensor::checkpoint(stop);
    rays_.reserve(n);
    for (std::uint32_t y = 0; y < size_.height; ++y) {
        for (std::uint32_t x = 0; x < size_.width; ++x) {
            if ((rays_.size() & 4095u) == 0) {
                tensor::checkpoint(stop);
            }
            const auto v = optics.camera.ray({double(x), double(y)});
            rays_.push_back({v.x, v.y});
        }
    }
}

void DepthRays::unproject(const Depth &d, mask::Window w, DepthPoints out,
                          const std::stop_token &stop) const {
    if (rays_.empty()) {
        throw std::invalid_argument("Missing ray grid");
    }
    project_points(d, w, size_, out, stop, [&](geo::Point2 pixel, double z) {
        const auto ray = rays_[std::size_t(pixel.y) * size_.width + std::size_t(pixel.x)];
        const geo::Point3 p{0.0 + ray.x * z, 0.0 + ray.y * z, z};
        if (!std::isfinite(p.x) || !std::isfinite(p.y)) {
            throw std::range_error("Back projection overflow");
        }
        return p;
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
    calibrated(d, shape, from.size);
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
