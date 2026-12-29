#include <didpix/apps/annotator/polys.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::annotator {

namespace {

geo::Polys checked(geo::Polys p) {
    auto status = geo::validate(p);
    if (status.issue != geo::PolyIssue::none) {
        throw std::invalid_argument(status.reason);
    }
    return p;
}

} // namespace

geo::Polys vertex(geo::Polys region, Ring ring, size_t i, Vertex action, geo::Point2 point) {
    auto &polygon = region.at(ring.polygon);
    auto &path = ring.hole ? polygon.holes.at(*ring.hole) : polygon.shell;
    if (path.size() > 1 && path.front() == path.back()) {
        path.pop_back();
    }
    if (action > Vertex::remove || i > path.size() ||
        (action != Vertex::insert && i == path.size())) {
        throw std::out_of_range("Unknown vertex");
    }
    if (action == Vertex::insert) {
        path.insert(path.begin() + i, point);
    } else if (action == Vertex::remove) {
        path.erase(path.begin() + i);
    } else {
        path[i] = point;
    }
    return checked(std::move(region));
}

geo::Polys hole(geo::Polys region, size_t polygon, geo::Ring boundary) {
    region.at(polygon).holes.push_back(std::move(boundary));
    return checked(std::move(region));
}

geo::Polys remove_hole(geo::Polys region, Ring ring) {
    auto &holes = region.at(ring.polygon).holes;
    if (!ring.hole || *ring.hole >= holes.size()) {
        throw std::out_of_range("Unknown hole");
    }
    holes.erase(holes.begin() + *ring.hole);
    return checked(std::move(region));
}

std::optional<geo::Point2> snap(img::View edges, geo::Point2 origin, geo::Point2 cursor,
                                double radius, size_t max_pixels) {
    auto x = cursor.x - origin.x - .5, y = cursor.y - origin.y - .5;
    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(radius) || radius < 0 ||
        edges.format() != img::Format::gray || edges.dtype() != img::DType::u8) {
        throw std::invalid_argument("Invalid edge search");
    }
    auto bound = [](double v, int n) { return static_cast<int>(std::clamp(v, 0., double(n))); };
    int left = bound(std::ceil(x - radius), edges.cols()),
        right = bound(std::floor(x + radius) + 1, edges.cols());
    int top = bound(std::ceil(y - radius), edges.rows()),
        bottom = bound(std::floor(y + radius) + 1, edges.rows());
    if (right <= left || bottom <= top) {
        return {};
    }
    if (size_t(bottom - top) > max_pixels / size_t(right - left)) {
        throw std::length_error("Snap window exceeds budget");
    }
    std::optional<geo::Point2> result;
    for (int j = top; j < bottom; ++j) {
        auto row = edges.row(j);
        for (int i = left; i < right; ++i) {
            if (row[i] == std::byte{0}) {
                continue;
            }
            auto d = std::hypot(i - x, j - y);
            if (d < radius || (!result && d == radius)) {
                radius = d;
                result = geo::Point2{origin.x + i + .5, origin.y + j + .5};
            }
        }
    }
    return result;
}

} // namespace didpix::apps::annotator
