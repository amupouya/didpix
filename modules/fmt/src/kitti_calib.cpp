#include "kitti.hpp"
#include <algorithm>
namespace didpix::fmt::kitti {
using namespace detail;
namespace {
template <size_t N> void load(Words w, std::optional<std::array<double, N>> &value) {
    if (value) {
        throw Invalid("duplicate matrix", w.line);
    }
    auto &a = value.emplace();
    for (auto &n : a) {
        n = w.number<double>("matrix value");
    }
    if (!w.next().empty()) {
        throw Invalid("matrix width", w.line);
    }
}
template <size_t N>
void emit(Output &out, Text key, const std::optional<std::array<double, N>> &m) {
    if (!m) {
        return;
    }
    out.word(key);
    for (double n : *m) {
        out.number(n);
    }
    out.end();
}
constexpr std::array<Text, 4> names{"P0:", "P1:", "P2:", "P3:"};
void verify_all(const Calibration &c) {
    bool any = false;
    for (unsigned i = 0; i < 4; ++i) {
        if (!c.projection[i]) {
            continue;
        }
        any = true;
        verify(c, i);
    }
    if (!any) {
        throw Invalid("no projection");
    }
}
} // namespace
Calibration calibration(io::Reader input, File file, ResourceKey revision, const Limits &l) {
    (void)profile(file.mode);
    Calibration out{file, revision};
    bool object = file.mode == Mode::object;
    lines(input, l, [&](Words w) {
        auto name = w.next();
        if (name.ends_with(':')) {
            name.remove_suffix(1);
        }
        if (name.size() == 2 && name[0] == 'P' && name[1] >= '0' && name[1] <= '3') {
            load(w, out.projection[name[1] - '0']);
        } else if (name == (object ? "R0_rect" : "R_rect")) {
            load(w, out.rectification);
        } else if (name == (object ? "Tr_velo_to_cam" : "Tr_velo_cam")) {
            load(w, out.lidar_camera);
        } else if (name == (object ? "Tr_imu_to_velo" : "Tr_imu_velo")) {
            load(w, out.imu_lidar);
        } else {
            throw Invalid("calibration dialect", w.line);
        }
    });
    verify_all(out);
    return out;
}
void detail::verify(const Calibration &c, unsigned camera) {
    if (camera >= 4 || !c.projection[camera]) {
        throw Invalid("missing projection");
    }
    auto &p = *c.projection[camera];
    if (!std::ranges::all_of(p, [](auto x) { return std::isfinite(x); }) || p[0] <= 0 ||
        p[5] <= 0 || p[10] == 0) {
        throw Invalid("camera projection");
    }
}
void detail::matrices(const Calibration &c, Output &out) {
    verify_all(c);
    bool object = c.file.mode == Mode::object;
    for (size_t i = 0; i < 4; ++i) {
        emit(out, names[i], c.projection[i]);
    }
    emit(out, object ? "R0_rect:" : "R_rect:", c.rectification);
    emit(out, object ? "Tr_velo_to_cam:" : "Tr_velo_cam:", c.lidar_camera);
    emit(out, object ? "Tr_imu_to_velo:" : "Tr_imu_velo:", c.imu_lidar);
}
} // namespace didpix::fmt::kitti
