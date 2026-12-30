#include <didpix/apps/review/spatial.hpp>
#include <array>
#include <cmath>
#include <stdexcept>

namespace didpix::apps::review {

namespace {

Residual compare(const Observation &row, const scene::Projection &projection,
                 const scene::Alignment &a, Tolerance t) {
    auto &v = row.view;
    Residual result{v.key, ann::resolve(v, a.to_version), a.from_version, a.to_version};
    if (row.previous) {
        if (*row.previous >= v.key.time) {
            throw std::invalid_argument("Non-increasing scene time");
        }
        result.gap = scene::gap(*row.previous, v.key.time) > t.gap_ns;
    }
    if (row.depth_m && (!std::isfinite(*row.depth_m) || *row.depth_m <= 0)) {
        throw std::invalid_argument("Invalid depth evidence");
    }
    if (row.pixel && (!std::isfinite(row.pixel->x) || !std::isfinite(row.pixel->y))) {
        throw std::invalid_argument("Nonfinite sensor pixel");
    }
    if (!v.sample) {
        return result;
    }
    result.category = row.label && row.peer_label && row.label != row.peer_label;
    if (!row.point) {
        return result;
    }
    if (projection.status == scene::Sight::nonfinite) {
        throw std::invalid_argument("Nonfinite scene point");
    }
    auto visible = projection.status == scene::Sight::visible;
    auto outside =
        projection.status == scene::Sight::outside || projection.status == scene::Sight::behind;
    if (v.authored) {
        result.visibility = (outside && v.authored->state == ann::Visibility::visible) ||
                            (visible && v.authored->state == ann::Visibility::outside);
    }
    if (row.pixel && projection.pixel) {
        result.pixels =
            std::hypot(row.pixel->x - projection.pixel->x, row.pixel->y - projection.pixel->y);
        result.reprojection = *result.pixels > t.pixels;
    }
    if (row.depth_m && visible) {
        result.meters = *row.depth_m - a.pose.apply(*row.point).z;
        result.depth = std::abs(*result.meters) > t.meters;
    }
    return result;
}

} // namespace

void spatial(const scene::Optics &camera, const scene::Alignment &alignment,
             std::span<const Observation> input, std::span<Residual> output, Tolerance t,
             std::stop_token stop) {
    if (input.size() != output.size() || !std::isfinite(t.pixels) || !std::isfinite(t.meters) ||
        t.pixels < 0 || t.meters < 0) {
        throw std::invalid_argument("Invalid spatial batch");
    }
    std::array<geo::Point3, 256> points{};
    std::array<std::uint8_t, 256> present{};
    std::array<scene::Projection, 256> projected;
    for (size_t start = 0; start < input.size();) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Spatial review cancelled");
        }
        auto n = std::min(input.size() - start, points.size());
        auto &first = input.front().view.key;
        for (size_t j = 0; j < n; ++j) {
            auto &row = input[start + j];
            auto &k = row.view.key;
            if (k.scene != first.scene || k.sensor != first.sensor || k.segment != first.segment) {
                throw std::invalid_argument("Mixed camera or segment");
            }
            present[j] = row.point && row.view.sample;
            if (present[j]) {
                points[j] = *row.point;
            }
        }
        scene::project(camera, alignment.pose, std::span(points).first(n),
                       std::span(projected).first(n), std::span(present).first(n));
        for (size_t j = 0; j < n; ++j) {
            output[start + j] = compare(input[start + j], projected[j], alignment, t);
        }
        start += n;
    }
}

} // namespace didpix::apps::review
