#include <didpix/geo/mesh.hpp>
#include <algorithm>
#include <numeric>

namespace didpix::geo {

namespace {

// Triangle/box separating axes: three box normals, one triangle normal
// and nine edge products. Cache the triangle intervals across grid blocks.
struct Interval {
    Vec3 axis;
    double lo, hi;

    bool misses(Vec3 center, Vec3 half) const {
        const double mid = dot(center, axis);
        const double radius =
            std::abs(axis.x) * half.x + std::abs(axis.y) * half.y + std::abs(axis.z) * half.z;
        return mid + radius < lo || mid - radius > hi;
    }
};

using Index = std::array<std::uint32_t, 3>;

} // namespace

std::vector<FaceCell> Mesh::voxels(const Grid3 &grid, VoxelBudget budget,
                                   std::stop_token stop) const {
    std::vector<FaceCell> out;
    auto shape = grid.shape();
    for (std::size_t id = 0; id < faces_.size(); ++id) {
        const auto [i, j, k] = faces_[id];
        const auto a = grid.local(vertices_[i]), b = grid.local(vertices_[j]),
                   c = grid.local(vertices_[k]);
        const auto u = b - a, v = c - a;
        std::array<Interval, 13> intervals;
        std::size_t count = 0;
        auto project = [&](Vec3 axis) {
            const auto x = dot(axis, u), y = dot(axis, v);
            if (!std::isfinite(x) || !std::isfinite(y)) {
                throw std::range_error("Grid projection overflow");
            }
            intervals[count++] = {axis, std::min({0., x, y}), std::max({0., x, y})};
        };
        project(cross(u, v));
        for (auto axis : {Vec3{1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, 0, 1}}) {
            project(axis);
            for (auto edge : {u, v, c - b}) {
                project(cross(edge, axis));
            }
        }
        // Reject whole empty blocks. At most 96 splits on a branch, even
        // for sparse grids that cannot fit in a dense occupancy array.
        auto visit = [&](auto &&self, Index lo, Index hi) -> void {
            if (stop.stop_requested()) {
                throw std::runtime_error("Voxel query cancelled");
            }
            if (!budget.blocks) {
                throw std::length_error("Voxel block budget exhausted");
            }
            --budget.blocks;
            const Vec3 half{.5 * (hi[0] - lo[0]), .5 * (hi[1] - lo[1]), .5 * (hi[2] - lo[2])};
            const auto center = Point3{double(lo[0]), double(lo[1]), double(lo[2])} + half - a;
            for (const auto &interval : intervals) {
                if (interval.misses(center, half)) {
                    return;
                }
            }
            unsigned axis = 0;
            for (unsigned s = 1; s < 3; ++s) {
                if (hi[s] - lo[s] > hi[axis] - lo[axis]) {
                    axis = s;
                }
            }
            if (hi[axis] - lo[axis] == 1) {
                if (out.size() == budget.pairs) {
                    throw std::length_error("Voxel pair budget exhausted");
                }
                out.push_back({id, {lo[0], lo[1], lo[2]}});
                return;
            }
            auto end = hi;
            end[axis] = std::midpoint(lo[axis], hi[axis]);
            self(self, lo, end);
            lo[axis] = end[axis];
            self(self, lo, hi);
        };
        visit(visit, {}, {shape.x, shape.y, shape.z});
    }
    return out;
}

} // namespace didpix::geo
