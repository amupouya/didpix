#include "kitti.hpp"

#include <algorithm>

namespace didpix::fmt::kitti {

namespace {

using detail::Output;
using detail::Text;
using detail::Words;

constexpr std::array<Text, 4> projection_names{"P0:", "P1:", "P2:", "P3:"};

// Both dialects use the same matrix layout. Keep the spelling used for
// parsing and writing together so a tracking file cannot acquire object keys.
struct MatrixNames {
    Text rectification;
    Text lidar_camera;
    Text imu_lidar;
};

constexpr MatrixNames matrix_names(Mode mode) {
    if (mode == Mode::object) {
        return {"R0_rect:", "Tr_velo_to_cam:", "Tr_imu_to_velo:"};
    }
    return {"R_rect:", "Tr_velo_cam:", "Tr_imu_velo:"};
}

// A trailing colon is optional on input. Writers always use the canonical key.
Text field_name(Text key) {
    if (key.ends_with(':')) {
        key.remove_suffix(1);
    }
    return key;
}

template <size_t N>
void read_matrix(Words words, std::optional<std::array<double, N>> &matrix) {
    if (matrix) {
        throw Invalid("duplicate matrix", words.line);
    }
    for (double &coefficient : matrix.emplace()) {
        coefficient = words.number<double>("matrix value");
    }
    if (!words.next().empty()) {
        throw Invalid("matrix width", words.line);
    }
}

template <size_t N>
void write_matrix(Output &output, Text key, const std::optional<std::array<double, N>> &matrix) {
    if (!matrix) {
        return;
    }
    output.word(key);
    for (double coefficient : *matrix) {
        output.number(coefficient);
    }
    output.end();
}

void verify_projections(const Calibration &calib) {
    bool found_camera = false;
    for (unsigned camera = 0; camera < calib.projection.size(); ++camera) {
        if (calib.projection[camera]) {
            detail::verify(calib, camera);
            found_camera = true;
        }
    }
    if (!found_camera) {
        throw Invalid("no projection");
    }
}

} // namespace

Calibration calibration(io::Reader input, File file, ResourceKey revision, const Limits &limits) {
    (void)profile(file.mode);
    const auto names = matrix_names(file.mode);
    Calibration result{file, revision};

    detail::lines(input, limits, [&](Words words) {
        const auto key = field_name(words.next());
        if (key.size() == 2 && key.front() == 'P' && key[1] >= '0' && key[1] <= '3') {
            const auto camera = static_cast<size_t>(key[1] - '0');
            read_matrix(words, result.projection[camera]);
        } else if (key == field_name(names.rectification)) {
            read_matrix(words, result.rectification);
        } else if (key == field_name(names.lidar_camera)) {
            read_matrix(words, result.lidar_camera);
        } else if (key == field_name(names.imu_lidar)) {
            read_matrix(words, result.imu_lidar);
        } else {
            throw Invalid("calibration dialect", words.line);
        }
    });

    verify_projections(result);
    return result;
}

void detail::verify(const Calibration &calib, unsigned camera) {
    if (camera >= calib.projection.size() || !calib.projection[camera]) {
        throw Invalid("missing projection");
    }

    // In a row-major 3 x 4 projection, the diagonal holds the two focal
    // lengths and the depth scale. The fourth column may contain a baseline.
    const auto &matrix = *calib.projection[camera];
    const bool finite =
        std::ranges::all_of(matrix, [](double value) { return std::isfinite(value); });
    if (!finite || matrix[0] <= 0 || matrix[5] <= 0 || matrix[10] == 0) {
        throw Invalid("camera projection");
    }
}

void detail::matrices(const Calibration &calib, Output &output) {
    verify_projections(calib);
    const auto names = matrix_names(calib.file.mode);
    for (size_t camera = 0; camera < calib.projection.size(); ++camera) {
        write_matrix(output, projection_names[camera], calib.projection[camera]);
    }
    write_matrix(output, names.rectification, calib.rectification);
    write_matrix(output, names.lidar_camera, calib.lidar_camera);
    write_matrix(output, names.imu_lidar, calib.imu_lidar);
}

} // namespace didpix::fmt::kitti
