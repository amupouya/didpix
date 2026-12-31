#include "readback.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::apps::converter {
namespace {

double distance(geo::XYXY a, geo::XYXY b) {
    return std::max({std::abs(a.x1 - b.x1), std::abs(a.y1 - b.y1), std::abs(a.x2 - b.x2),
                     std::abs(a.y2 - b.y2)});
}

bool same(const Sidecar &a, const Sidecar &b) {
    return a.request == b.request && a.file == b.file && a.width == b.width &&
           a.height == b.height && a.license == b.license && a.attributes == b.attributes &&
           a.rows == b.rows;
}

} // namespace

bool Verification::passed() const noexcept {
    return identity && !missing && !extra && !classes && !outside_tolerance && !syntax.rejected &&
           !syntax.invalid;
}

Verification verify(const Plan &plan, const Mapping &mapping, const Artifact &actual,
                    double tolerance, const fmt::yolo_txt::Limits &limits) {
    const auto &expected = detail::verify_inputs(plan, mapping, tolerance, limits);
    if (!same(expected, actual.identity)) {
        return {};
    }
    return detail::verify_rows(plan, mapping, actual.labels, tolerance, limits);
}

const Sidecar &detail::verify_inputs(const Plan &plan, const Mapping &mapping, double tolerance,
                                     const fmt::yolo_txt::Limits &limits) {
    const auto &expected = plan.preview().identity();
    plan.require(expected.request);
    if (mapping.revision() != expected.request.key.mapping || !std::isfinite(tolerance) ||
        tolerance < 0) {
        throw std::invalid_argument("Invalid verification vocabulary or pixel tolerance");
    }
    if (limits.stop.stop_requested()) {
        throw data::Cancelled();
    }
    return expected;
}

Verification detail::verify_rows(const Plan &plan, const Mapping &mapping, const io::Reader &labels,
                                 double tolerance, const fmt::yolo_txt::Limits &limits) {
    const auto &expected = plan.preview().identity();
    Verification result;
    result.identity = true;
    size_t row = 0;
    const auto extent = geo::Size2{double(expected.width), double(expected.height)};
    const auto boxes = plan.preview().boxes();
    auto inspect = [&](const fmt::yolo_txt::Batch &batch) {
        auto pixels = fmt::yolo_txt::pixels(batch, extent, limits);
        for (size_t i = 0; i < batch.rows.size(); ++i) {
            if (row == boxes.size()) {
                ++result.extra;
                continue;
            }
            const auto &link = expected.rows[row];
            auto index = batch.rows[i].category;
            bool changed = index != link.index || mapping.classes().decode(index) != link.target;
            result.classes += changed;
            auto drift = distance(boxes[row++], pixels[i]);
            if (drift > result.max_pixels) {
                result.max_pixels = drift;
                result.worst = link.object;
            }
            result.outside_tolerance += drift > tolerance;
            if ((changed || drift > tolerance) && result.examples.size() < limits.examples) {
                result.examples.push_back(link.object);
            }
        }
    };
    result.syntax = fmt::yolo_txt::scan(labels, {}, 512, inspect, limits);
    result.missing = boxes.size() - row;
    // A rejected row can shift every subsequent association. Do not retain
    // object-level witnesses from a positional join that cannot be trusted.
    if (result.syntax.rejected || result.missing || result.extra) {
        result.classes = 0;
        result.outside_tolerance = 0;
        result.max_pixels = 0;
        result.examples.clear();
        result.worst.reset();
    }
    return result;
}
} // namespace didpix::apps::converter
