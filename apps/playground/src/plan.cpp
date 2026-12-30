#include <didpix/apps/playground/plan.hpp>

#include <algorithm>
#include <cmath>
#include <climits>

namespace didpix::apps::playground {

namespace {

using enum img::Format;
using enum img::DType;

void require(bool ok, const char *reason) {
    if (!ok) {
        throw std::invalid_argument(reason);
    }
}

void kernel(int n) {
    require(n > 0 && n <= 255 && n % 2 == 1, "Expected an odd kernel in [1,255]");
}

void warp(Stage &stage, const Warp &w) {
    auto &s = stage.output;
    auto &op = w.operation;
    auto &sample = w.sampling;
    require(w.width > 0 && w.height > 0 && sample.method <= img::Sample::lanczos &&
                sample.border <= img::Border::reflect &&
                std::ranges::all_of(sample.fill, [](double x) { return std::isfinite(x); }),
            "Invalid warp settings");
    if (auto crop = std::get_if<pipe::Crop>(&op)) {
        require(crop->left >= 0 && crop->top >= 0 && crop->left <= s.width - w.width &&
                    crop->top <= s.height - w.height,
                "Crop outside image");
    } else if (auto pad = std::get_if<pipe::Pad>(&op)) {
        require(pad->left >= 0 && pad->top >= 0 && pad->left <= w.width - s.width &&
                    pad->top <= w.height - s.height,
                "Invalid padded canvas");
    } else if (auto orient = std::get_if<pipe::Orient>(&op)) {
        require(orient->exif >= 1 && orient->exif <= 8, "Invalid orientation");
        if (orient->exif >= 5) {
            std::swap(s.width, s.height);
        }
        require(s.width == w.width && s.height == w.height, "Orientation shape mismatch");
    } else if (std::holds_alternative<pipe::Reflect>(op)) {
        require(s.width == w.width && s.height == w.height, "Reflection shape mismatch");
    } else {
        bool project = std::holds_alternative<pipe::Project>(op);
        if (project || sample.method == img::Sample::nearest) {
            require(std::max({s.width, s.height, w.width, w.height}) < 32767,
                    "Warp exceeds sampling range");
        }
        if (project) {
            require(sample.method != img::Sample::area, "Area sampling cannot project");
        }
        if (std::holds_alternative<pipe::Letterbox>(op)) {
            require(sample.border == img::Border::constant, "Letterbox requires constant padding");
        }
    }
    s.width = w.width;
    s.height = w.height;
    stage.global = true;
}

struct Filter {
    Stage &stage;
    Spec &s;

    void operator()(pipe::Blur b) const {
        kernel(b.size);
        require(std::isfinite(b.sigma) && b.sigma >= 0, "Invalid sigma");
        stage.halo = b.size / 2;
    }

    void operator()(pipe::Sharpen b) const {
        require(b.amount >= 0 && b.amount <= 64, "Invalid sharpening amount");
        (*this)(pipe::Blur{b.size, b.sigma});
    }

    void operator()(pipe::Morphology m) const {
        kernel(m.width);
        kernel(m.height);
        require(m.operation <= img::Morph::black_hat && m.element <= img::Element::ellipse &&
                    m.iterations >= 1 && m.iterations <= 64,
                "Invalid morphology");
        bool twice = m.operation >= img::Morph::open && m.operation != img::Morph::gradient;
        stage.halo = (std::max(m.width, m.height) / 2) * m.iterations * (twice ? 2 : 1);
    }

    void gray8() const { require(s.format == gray && s.dtype == u8, "Operation requires gray u8"); }

    void operator()(pipe::Canny c) const {
        gray8();
        require(c.low >= 0 && c.high >= c.low && c.high <= 1e6 &&
                    (c.aperture == 3 || c.aperture == 5 || c.aperture == 7),
                "Invalid Canny settings");
        stage.global = true;
    }

    void operator()(pipe::Equalize) const {
        gray8();
        stage.global = true;
    }

    void operator()(pipe::Threshold t) const {
        gray8();
        require(t.method <= img::Threshold::triangle && t.cutoff >= 0 && t.cutoff <= 255,
                "Invalid threshold");
        stage.global = t.method != img::Threshold::fixed;
    }

    void operator()(pipe::Saturation a) const {
        require(s.dtype == u8 && (s.format == rgb || s.format == bgr) && a.factor >= 0 &&
                    a.factor <= 16,
                "Invalid saturation");
    }

    void operator()(const pipe::Tone &a) const {
        require(s.dtype == u8 && s.format <= bgra &&
                    (a.curves.size() == 1 || (a.curves.size() == 3 && s.channels() >= 3)),
                "Invalid tone channels");
    }

    void operator()(pipe::Color) const {}
};

void resolve(Stage &stage, const Operation &op) {
    auto &s = stage.output;
    require(!s.axes, "Normalization must be terminal");
    if (auto w = std::get_if<Warp>(&op)) {
        return warp(stage, *w);
    }
    if (auto e = std::get_if<Effect>(&op)) {
        require(e->target.has_value() == std::holds_alternative<pipe::Color>(e->operation),
                "Only color conversion needs an output format");
        if (e->target) {
            auto special = [](img::Format f) { return f == hsv || f == lab; };
            require(s.dtype != u16 || s.format == *e->target ||
                        (!special(s.format) && !special(*e->target)),
                    "HSV and Lab require u8 or f32");
            s.format = *e->target;
        }
        std::visit(Filter{stage, s}, e->operation);
        return;
    }
    auto &p = std::get<pipe::Packing>(op);
    require(!p.channels.empty() && p.channels.size() <= 4 && p.axes <= img::Axes::chw,
            "Invalid packing");
    for (auto c : p.channels) {
        require(c.index >= 0 && c.index < s.channels() && std::isfinite(c.scale) &&
                    std::isfinite(c.bias),
                "Invalid normalization channel");
    }
    s.axes = p.axes;
    s.packed_channels = static_cast<int>(p.channels.size());
    s.dtype = f32;
}

} // namespace

int Spec::channels() const {
    return axes ? packed_channels : img::channels(format);
}

pipe::Layout Spec::layout() const {
    require(width > 0 && height > 0 && (dtype == u8 || dtype == u16 || dtype == f32),
            "Invalid image signature");
    size_t item = dtype == u8 ? 1 : dtype == u16 ? 2 : 4;
    size_t w = width, h = height, c = channels();
    require(c > 0 && c <= 4 && w <= INT_MAX / (item * c), "Invalid pixel layout");
    if (axes == img::Axes::chw) {
        return {{c, h, w}, item};
    }
    return {{h, w, c}, item};
}

Spec describe(img::View v) {
    return {v.cols(), v.rows(), v.format(), v.dtype()};
}

Plan::Plan(Recipe recipe, Spec source, size_t limit, std::optional<data::Id> through)
    : recipe_(std::move(recipe)), source_(source), through_(through) {
    require(!source.axes && !source.packed_channels, "Expected image input");
    auto original = source.layout().bytes();
    auto steps = recipe_.steps();
    if (through) {
        steps = steps.first(recipe_.index(*through) + 1);
    }
    stages_.reserve(steps.size());
    for (size_t i = 0; i < steps.size(); ++i) {
        if (!steps[i].enabled) {
            continue;
        }
        Stage stage{i, output()};
        resolve(stage, steps[i].operation);
        auto &block = blocks_[stages_.size() % 2];
        block = std::max(block, stage.output.layout().bytes());
        stages_.push_back(stage);
    }
    if (stages_.empty()) {
        blocks_[0] = original;
    }
    if (blocks_[0] > limit || blocks_[1] > limit - blocks_[0]) {
        throw std::length_error("Playground workspace limit");
    }
}

} // namespace didpix::apps::playground
