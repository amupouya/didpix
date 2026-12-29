#include <didpix/pipe/spatial.hpp>
#include <didpix/tensor/view.hpp>

namespace didpix::pipe {

Cloud cloud(std::span<const scene::Sweep> sweeps, const geo::Grid3 *region, size_t max_points,
            std::stop_token stop) {
    tensor::checkpoint(stop);
    size_t total = 0;
    for (const auto &sweep : sweeps) {
        if (sweep.points.size() > max_points - total) {
            throw std::length_error("Point input exceeds budget");
        }
        total += sweep.points.size();
    }
    Cloud result;
    result.counts = scene::scan(
        sweeps, region,
        [&](auto batch) { result.points.insert(result.points.end(), batch.begin(), batch.end()); },
        stop);
    // Missing and nonfinite points were never candidates for deliberate dropout.
    if (result.counts.filtered) {
        result.dropped.reserve(result.counts.filtered);
        for (const auto &sweep : sweeps) {
            if (sweep.selected.empty()) {
                continue;
            }
            for (size_t row = 0; row < sweep.points.size(); ++row) {
                if (row % 4096 == 0) {
                    tensor::checkpoint(stop);
                }
                if (!sweep.selected[row] && geo::present(sweep.valid, row) &&
                    geo::finite(sweep.points[row])) {
                    result.dropped.push_back(sweep.attributes.get().ref(row));
                }
            }
        }
    }
    return result;
}

Representatives thin(std::span<const scene::Sweep> sweeps, geo::Grid3 grid, size_t max_points,
                     std::stop_token stop) {
    const scene::Preview preview(sweeps, grid, max_points, stop);
    Representatives result{preview.counts()};
    result.points.reserve(preview.size());
    result.contributors.reserve(result.counts.kept);
    result.offsets.reserve(preview.size() + 1);
    result.offsets.push_back(0);
    for (size_t i = 0; i < preview.size(); ++i) {
        tensor::checkpoint(stop);
        // Preview sorts members by source, so input sweep order cannot change the representative.
        const auto group = preview.members(i);
        result.points.push_back(group.front());
        for (const auto &point : group) {
            result.contributors.push_back(point.ref);
        }
        result.offsets.push_back(result.contributors.size());
    }
    return result;
}

} // namespace didpix::pipe
