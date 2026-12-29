#include <didpix/pipe/spatial.hpp>
#include <didpix/geo/warp.hpp>
#include <didpix/tensor/view.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>

namespace didpix::pipe {

namespace {

const geo::Pose &checked(const Spatial &motion) {
    const auto &pose = motion.step.pose;
    if (motion.mode != Motion::reframe &&
        (motion.mode != Motion::perturb || pose.source() != pose.target())) {
        throw std::invalid_argument("Scene perturbations require a fixed frame");
    }
    return pose;
}

template <class T, class Apply>
void blocks(std::span<const T> input, std::span<T> output, std::stop_token stop, Apply apply) {
    tensor::checkpoint(stop);
    // Check disjointness across all blocks so a write cannot damage a later input.
    buf::check_batch(input, output);
    while (!input.empty()) {
        tensor::checkpoint(stop);
        const auto count = std::min<size_t>(4096, input.size());
        apply(input.first(count), output.first(count));
        input = input.subspan(count);
        output = output.subspan(count);
    }
}

} // namespace

void move_points(const Spatial &motion, std::span<const geo::Point3> input,
                 std::span<geo::Point3> output, std::stop_token stop) {
    const auto &pose = checked(motion);
    blocks(input, output, stop, [&](auto from, auto to) { pose.apply(from, to); });
}

void move_boxes(const Spatial &motion, std::span<const geo::Cuboid> input,
                std::span<geo::Cuboid> output, std::stop_token stop) {
    const auto &pose = checked(motion);
    blocks(input, output, stop, [&](auto from, auto to) { geo::warp(pose, from, to); });
}

geo::Pose camera_pose(const Spatial &motion, const geo::Pose &original) {
    const auto &pose = checked(motion);
    if (pose.source() != original.source()) {
        throw std::invalid_argument("Camera frame mismatch");
    }
    if (motion.mode == Motion::perturb) {
        return original;
    }
    // A new world coordinate must first be mapped back to the original sensor basis.
    return geo::then(geo::inverse(pose), original);
}

std::vector<Triangle> faces(const Spatial &motion, const scene::Surface &surface,
                            std::span<const size_t> selected, size_t max_faces,
                            std::stop_token stop) {
    const auto &pose = checked(motion);
    tensor::checkpoint(stop);
    if (selected.size() > max_faces) {
        throw std::length_error("Face selection exceeds budget");
    }
    const auto &mesh = surface.geometry();
    std::vector<Triangle> result;
    result.reserve(selected.size());
    for (auto index : selected) {
        tensor::checkpoint(stop);
        if (index >= mesh.faces().size()) {
            throw std::out_of_range("Unknown face");
        }
        auto &triangle = result.emplace_back();
        triangle.face = surface.faces().ref(index);
        for (size_t corner = 0; corner < 3; ++corner) {
            const auto vertex = mesh.faces()[index][corner];
            triangle.vertices[corner] = surface.vertices().ref(vertex);
            triangle.positions[corner] = pose.apply(mesh.vertices()[vertex]);
        }
    }
    return result;
}

std::vector<Voxel> voxels(const Spatial &motion, const scene::Volume &volume, geo::Cell begin,
                          geo::Cell end, size_t max_cells, std::stop_token stop) {
    const auto &pose = checked(motion);
    tensor::checkpoint(stop);
    const auto &grid = volume.grid();
    const auto size = grid.shape();
    if (pose.source() != volume.frame() || begin.x > end.x || begin.y > end.y || begin.z > end.z ||
        end.x > size.x || end.y > size.y || end.z > size.z) {
        throw std::invalid_argument("Invalid volume frame or window");
    }
    // Grid3 already proves the enclosing volume fits in uint64_t.
    const auto count = uint64_t(end.x - begin.x) * (end.y - begin.y) * (end.z - begin.z);
    if (count > max_cells) {
        throw std::length_error("Voxel window exceeds budget");
    }
    std::vector<Voxel> result;
    if (!count) {
        return result;
    }
    result.reserve(count);
    for (auto z = begin.z; z < end.z; ++z) {
        for (auto y = begin.y; y < end.y; ++y) {
            for (auto x = begin.x; x < end.x; ++x) {
                tensor::checkpoint(stop);
                const geo::Cell cell{x, y, z};
                result.push_back({{volume.source(), grid.linear(cell)},
                                  pose.apply(grid.center(cell)),
                                  volume.state(cell)});
            }
        }
    }
    return result;
}

} // namespace didpix::pipe
