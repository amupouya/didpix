#include <didpix/predict/spatial.hpp>
#include <didpix/geo/warp.hpp>

#include <stdexcept>

namespace didpix::predict {
namespace {
template <class Point>
std::vector<Landmark<Point>> decode(Matrix m, const ann::Skeleton &s, double threshold,
                                    size_t fields, auto &&map) {
    (void)probability(threshold, Activation::probability);
    if (m.rows() != s.points().size() || m.fields() != fields) {
        throw std::invalid_argument("Skeleton dimensions disagree");
    }
    std::vector<Landmark<Point>> out;
    out.reserve(m.rows());
    for (size_t i = 0; i < m.rows(); ++i) {
        double score = probability(m.at(i, fields - 1), Activation::probability);
        std::optional<Point> p;
        if (score >= threshold) {
            p = map(i);
        }
        out.push_back({s.points()[i].id, p, score});
    }
    return out;
}
} // namespace

std::vector<Landmark<geo::Point2>> joints(Matrix m, const ann::Skeleton &s, const pipe::Path &path,
                                          double threshold) {
    return decode<geo::Point2>(m, s, threshold, 3,
                               [&](size_t i) { return path.backward({m.at(i, 0), m.at(i, 1)}); });
}

std::vector<Landmark<geo::Point3>> joints(Matrix m, const ann::Skeleton &s, const geo::Pose &pose,
                                          double threshold) {
    return decode<geo::Point3>(m, s, threshold, 4, [&](size_t i) {
        return pose.apply({m.at(i, 0), m.at(i, 1), m.at(i, 2)});
    });
}

std::vector<Volume> volumes(Matrix m, const Classes &classes, const geo::Pose &pose, Anchor anchor,
                            size_t limit, std::stop_token stop) {
    if ((m.fields() != 9 && m.fields() != 12) ||
        (anchor != Anchor::center && anchor != Anchor::lower_z)) {
        throw std::invalid_argument("Invalid cuboid head");
    }
    std::vector<Volume> out;
    for (size_t i = 0; i < m.rows(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Volume prediction cancelled");
        }
        auto v = [&](size_t j) { return double(m.at(i, j)); };
        double channel = v(m.fields() - 1);
        if (!(channel >= 0 && channel < classes.size()) || channel != std::floor(channel)) {
            throw std::invalid_argument("Unknown volume channel");
        }
        auto score = classes.resolve(static_cast<size_t>(channel), v(m.fields() - 2));
        if (!score) {
            continue;
        }
        if (out.size() == limit) {
            throw std::length_error("Cuboid limit");
        }
        auto rotation = m.fields() == 9 ? geo::axis_angle({0, 0, 1}, v(6))
                                        : geo::Rotation(v(6), v(7), v(8), v(9));
        geo::Cuboid box{{v(0), v(1), v(2)}, {v(3), v(4), v(5)}, rotation};
        if (anchor == Anchor::lower_z) {
            auto shift = rotation.apply({0, 0, v(5) / 2});
            box.center.x += shift.x;
            box.center.y += shift.y;
            box.center.z += shift.z;
        }
        out.push_back({i, pose.target(), geo::warp(pose, box), *score});
    }
    return out;
}

void depth(const scene::Depth &source, mask::Window window, std::span<scene::Reading> output,
           std::optional<double> gate, std::stop_token stop) {
    if (gate) {
        (void)probability(*gate, Activation::probability);
        if (!source.confidence) {
            throw std::invalid_argument("Missing predicted depth confidence");
        }
    }
    scene::read_depth(source, window, output, stop);
    if (gate) {
        for (auto &r : output) {
            if (r.valid && (!r.confidence || *r.confidence < *gate)) {
                r.valid = false;
                r.meters.reset();
            }
        }
    }
}
} // namespace didpix::predict
