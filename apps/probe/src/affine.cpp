#include <didpix/apps/probe/affine.hpp>
#include <didpix/tensor/cast.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::probe {

namespace {
// Online centered products avoid cancellation when the capture has a large bias.
// The nine covariances serve all six permutations without rereading the image.
struct Moments {
    size_t n = 0;
    Triple x{}, y{}, xx{}, yy{};
    std::array<Triple, 3> xy{};

    void add(Triple source, Triple value) {
        ++n;
        Triple dx{};
        for (int i = 0; i < 3; ++i) {
            dx[i] = source[i] - x[i];
            auto dy = value[i] - y[i];
            x[i] += dx[i] / n;
            y[i] += dy / n;
            xx[i] += dx[i] * (source[i] - x[i]);
            yy[i] += dy * (value[i] - y[i]);
        }
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                xy[i][j] += dx[i] * (value[j] - y[j]);
            }
        }
    }
};
} // namespace

std::vector<Fit> fit(img::View rgb, tensor::View v, Region r, std::stop_token stop) {
    auto h = size_t(rgb.rows()), w = size_t(rgb.cols());
    auto &layout = v.layout();
    if (rgb.format() != img::Format::rgb || rgb.dtype() != tensor::DType::u8 ||
        layout.shape() != tensor::Shape{h, w, 3} || v.dtype() == tensor::DType::boolean ||
        !r.width || !r.height || r.left > w || r.top > h || r.width > w - r.left ||
        r.height > h - r.top) {
        throw std::invalid_argument(
            "Expected matching RGB8 and HWC input with a valid content region");
    }
    Moments m;
    size_t border = 0;
    Triple pad{}, noise{};
    bool valid = true;
    auto &s = layout.strides();
    tensor::visit(v.dtype(), [&]<class T>() {
        for (size_t y = 0; y < h; ++y) {
            tensor::checkpoint(stop);
            auto row = rgb.row(y);
            auto base = layout.origin() + y * s[0];
            for (size_t x = 0; x < w; ++x) {
                Triple value{};
                for (size_t i = 0; i < 3; ++i) {
                    auto index = base + x * s[1] + i * s[2];
                    value[i] = double(tensor::load<T>(v.storage().data() + index * sizeof(T)));
                    if (!std::isfinite(value[i])) {
                        valid = false;
                        return;
                    }
                }
                if (x >= r.left && x < r.left + r.width && y >= r.top && y < r.top + r.height) {
                    m.add({double(row[x * 3]), double(row[x * 3 + 1]), double(row[x * 3 + 2])},
                          value);
                } else {
                    ++border;
                    for (int i = 0; i < 3; ++i) {
                        auto d = value[i] - pad[i];
                        pad[i] += d / border;
                        noise[i] += d * (value[i] - pad[i]);
                    }
                }
            }
        }
    });
    if (!valid || m.n < 3) {
        return {};
    }
    for (int i = 0; i < 3; ++i) {
        if (!(m.xx[i] > 0 && m.yy[i] > 0 && std::isfinite(m.yy[i]) && std::isfinite(noise[i]))) {
            return {};
        }
    }
    std::vector<Fit> out;
    std::array order{0, 1, 2};
    do {
        Fit f{order, {}, {}, {}, 0};
        if (border) {
            f.padding = pad;
        }
        for (int j = 0; j < 3; ++j) {
            auto i = order[j];
            auto cov = m.xy[i][j];
            f.scale[j] = cov / m.xx[i];
            f.offset[j] = m.y[j] - m.x[i] * f.scale[j];
            auto residual = std::max(0., m.yy[j] - cov * f.scale[j]);
            auto relative = residual / m.yy[j];
            if (border) {
                relative = std::max(relative, (noise[j] / border) / (m.yy[j] / m.n));
            }
            f.error = std::max(f.error, std::sqrt(relative));
        }
        if (std::isfinite(f.error)) {
            out.push_back(f);
        }
    } while (std::next_permutation(order.begin(), order.end()));
    std::ranges::stable_sort(out, {}, &Fit::error);
    return out;
}

} // namespace didpix::apps::probe
