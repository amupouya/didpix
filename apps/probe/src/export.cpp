#include <didpix/apps/probe/export.hpp>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <sstream>

namespace didpix::apps::probe {

namespace {
template <class T>
std::string list(const std::array<T, 3> &v) {
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << std::setprecision(17) << v[0] << ", " << v[1] << ", " << v[2];
    return s.str();
}

bool first(Axes a) {
    return a == Axes::chw || a == Axes::nchw;
}

bool batch(Axes a) {
    return a == Axes::nhwc || a == Axes::nchw;
}

std::string opencv(const Candidate &c) {
    auto &g = c.geometry;
    auto &f = c.transform;
    auto axes = c.layout.axes;
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << "#include <opencv2/imgproc.hpp>\n\ncv::Mat preprocess(const cv::Mat& rgb) {\n"
      << "    CV_Assert(rgb.type() == CV_8UC3 && rgb.cols == " << g.source.width
      << " && rgb.rows == " << g.source.height << ");\n"
      << "    cv::Mat scaled;\n    cv::resize(rgb, scaled, cv::Size(" << g.resized.width << ", "
      << g.resized.height << "), 0, 0, cv::"
      << (c.kernel == img::Sample::nearest ? "INTER_NEAREST_EXACT" : "INTER_LINEAR") << ");\n"
      << "    constexpr int h = " << g.output.height << ", w = " << g.output.width << ";\n"
      << "    const int shape[] = {" << (batch(axes) ? "1, " : "")
      << (first(axes) ? "3, h, w" : "h, w, 3") << "};\n"
      << "    cv::Mat out(" << (batch(axes) ? 4 : 3) << ", shape, CV_32F);\n"
      << "    constexpr int order[] = {" << list(f.order) << "};\n"
      << "    constexpr double scale[] = {" << list(f.scale) << "}, bias[] = {" << list(f.offset)
      << "};\n"
      << "    constexpr double pad[] = {" << list(f.padding.value_or(Triple{})) << "};\n"
      << "    for (int y = 0; y < h; ++y) {\n"
      << "        int v = y - (" << g.y << ");\n"
      << "        for (int x = 0; x < w; ++x) {\n"
      << "            int u = x - (" << g.x << ");\n"
      << "            bool inside = u >= 0 && u < scaled.cols && v >= 0 && v < scaled.rows;\n"
      << "            for (int i = 0; i < 3; ++i) {\n"
      << "                auto at = "
      << (first(axes) ? "(size_t(i) * h + y) * w + x" : "(size_t(y) * w + x) * 3 + i") << ";\n"
      << "                out.ptr<float>()[at] = float(inside ? scaled.at<cv::Vec3b>(v, "
         "u)[order[i]] * scale[i] + bias[i] : pad[i]);\n"
      << "            }\n        }\n    }\n    return out;\n}\n";
    return s.str();
}

// Exact nearest implementations can disagree at rounding boundaries. Test
// the underlying index map once per axis before emitting a portable resize.
bool compatible(unsigned from, unsigned to) {
    if (from >= 32767 || to >= 32767) {
        return false;
    }
    std::vector<uint16_t> a(from), b(to);
    std::iota(a.begin(), a.end(), 0);
    img::View src({std::as_bytes(std::span(a)), tensor::DType::u16, tensor::Layout({1, from})},
                  img::Format::gray);
    img::Writable dst(
        {std::as_writable_bytes(std::span(b)), tensor::DType::u16, tensor::Layout({1, to})},
        img::Format::gray);
    img::resize(src, dst, img::Sample::nearest);
    for (unsigned i = 0; i < to; ++i) {
        auto expected = (uint64_t(2 * i + 1) * from) / (2 * to);
        if (b[i] != expected || unsigned((i + .5f) * (float(from) / to)) != expected) {
            return false;
        }
    }
    return true;
}

std::string torchvision(const Candidate &c) {
    auto &g = c.geometry;
    auto &f = c.transform;
    auto axes = c.layout.axes;
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << "import torch\nfrom torchvision.transforms import functional as F, InterpolationMode\n\n"
      << "def preprocess(rgb):\n"
      << "    if rgb.dtype != torch.uint8 or tuple(rgb.shape) != (3, " << g.source.height << ", "
      << g.source.width << "):\n"
      << "        raise ValueError('Expected fixed-size RGB8 CHW')\n"
      << "    x = F.resize(rgb, [" << g.resized.height << ", " << g.resized.width
      << "], interpolation=InterpolationMode.NEAREST_EXACT)\n";
    if (g.mode == Mode::center) {
        s << "    x = F.crop(x, " << -g.y << ", " << -g.x << ", " << g.output.height << ", "
          << g.output.width << ")\n";
    }
    s << "    x = x[[" << list(f.order) << "]].to(torch.float64)\n"
      << "    x = x * x.new_tensor([" << list(f.scale) << "])[:, None, None] + x.new_tensor(["
      << list(f.offset) << "])[:, None, None]\n";
    if (f.padding) {
        s << "    canvas = x.new_tensor([" << list(*f.padding) << "])[:, None, None].expand(3, "
          << g.output.height << ", " << g.output.width << ").clone()\n"
          << "    canvas[:, " << g.y << ":" << g.y + int(g.resized.height) << ", " << g.x << ":"
          << g.x + int(g.resized.width) << "] = x\n    x = canvas\n";
    }
    s << "    return x.float()" << (first(axes) ? "" : ".permute(1, 2, 0)")
      << (batch(axes) ? ".unsqueeze(0)" : "") << ".contiguous()\n";
    return s.str();
}
} // namespace

Program generate(const Inference &r, Backend backend) {
    if (backend != Backend::opencv && backend != Backend::torchvision) {
        throw std::invalid_argument("Unknown target backend");
    }
    auto c = r.unique();
    if (!c) {
        return {r.plausible ? Blocker::ambiguous : Blocker::unknown, {}};
    }
    auto &g = c->geometry;
    if (c->dtype != tensor::DType::f32 || c->layout.channels != 3 || c->layout.batch != 1 ||
        c->layout.axes < Axes::hwc || c->layout.axes > Axes::nchw ||
        c->layout.width != g.output.width || c->layout.height != g.output.height) {
        return {Blocker::signature, {}};
    }
    auto normalized = geometry(g.source, g.output, g.mode);
    auto order = c->transform.order;
    std::ranges::sort(order);
    if (order != std::array{0, 1, 2} || normalized.x != g.x || normalized.y != g.y ||
        normalized.resized.width != g.resized.width ||
        normalized.resized.height != g.resized.height ||
        c->transform.padding.has_value() !=
            (g.mode == Mode::letterbox &&
             (g.output.width != g.resized.width || g.output.height != g.resized.height))) {
        return {Blocker::signature, {}};
    }
    for (auto values :
         {c->transform.scale, c->transform.offset, c->transform.padding.value_or(Triple{})}) {
        for (auto v : values) {
            if (!std::isfinite(v)) {
                return {Blocker::residual, {}};
            }
        }
    }
    if (!(c->transform.error >= 0 && c->transform.error <= 1e-5)) {
        return {Blocker::residual, {}};
    }
    if (backend == Backend::torchvision) {
        if (c->kernel != img::Sample::nearest || !compatible(g.source.width, g.resized.width) ||
            !compatible(g.source.height, g.resized.height)) {
            return {Blocker::sampling, {}};
        }
        return {Blocker::none, torchvision(*c)};
    }
    if (c->kernel != img::Sample::nearest && c->kernel != img::Sample::linear) {
        return {Blocker::sampling, {}};
    }
    return {Blocker::none, opencv(*c)};
}

} // namespace didpix::apps::probe
