#include "paths_ops.hpp"
#include "paths_metric.hpp"
#include "paths_runs.hpp"

namespace didpix::geo {

namespace {

// Neumaier summation keeps short edges when the running length is much larger.
struct Sum {
    long double total = 0, error = 0;

    void add(long double edge) {
        const auto next = total + edge;
        error += total >= edge ? (total - next) + edge : (edge - next) + total;
        total = next;
    }

    double value() const { return path_detail::narrow(total + error); }
};

template <class Point>
double measure_path(std::span<const Point> path, Presence mask,
                    std::span<std::optional<double>> prefix) {
    if (!prefix.empty()) {
        path_detail::check_output(path, mask, prefix);
    }
    Sum total;
    path_detail::runs(
        path, mask,
        [&](std::size_t begin, std::size_t end) {
            Sum run;
            if (!prefix.empty()) {
                prefix[begin] = 0;
            }
            for (auto i = begin + 1; i < end; ++i) {
                const auto edge = path_detail::magnitude(path_detail::vec(path[i]) -
                                                         path_detail::vec(path[i - 1]));
                total.add(edge);
                if (!prefix.empty()) {
                    run.add(edge);
                    prefix[i] = run.value();
                }
            }
        },
        [&](std::size_t i) {
            if (!prefix.empty()) {
                prefix[i].reset();
            }
        });
    return total.value();
}

} // namespace

double length(std::span<const Point2> path, Presence mask,
              std::span<std::optional<double>> prefix) {
    return measure_path(path, mask, prefix);
}

double length(std::span<const Point3> path, Presence mask,
              std::span<std::optional<double>> prefix) {
    return measure_path(path, mask, prefix);
}

} // namespace didpix::geo
