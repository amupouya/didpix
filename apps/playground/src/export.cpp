#include <didpix/apps/playground/export.hpp>

#include <iomanip>
#include <sstream>

namespace didpix::apps::playground {

namespace {
struct Python {
    std::ostringstream out;
    std::vector<Blocker> issues;
    data::Id id{};
    Spec input;

    explicit Python(Spec s) : input(s) {
        out.imbue(std::locale::classic());
        out << std::setprecision(17);
        auto type = s.dtype == img::DType::u8    ? "uint8"
                    : s.dtype == img::DType::u16 ? "uint16"
                                                 : "float32";
        out << "import cv2 as cv\nimport numpy as np\n\n\ndef apply(image):\n"
            << "    if image.dtype != np." << type << " or image.shape != (" << s.height << ", "
            << s.width;
        if (s.channels() > 1) {
            out << ", " << s.channels();
        }
        out << "):\n        raise ValueError('Unexpected input shape or dtype')\n    x = "
               "image.copy(order='C')\n";
    }

    void operator()(const Warp &w) {
        auto &op = w.operation;
        if (auto c = std::get_if<pipe::Crop>(&op)) {
            out << "    x = x[" << c->top << ":" << c->top + w.height << ", " << c->left << ":"
                << c->left + w.width << "].copy()\n";
        } else if (std::holds_alternative<pipe::Resize>(op)) {
            constexpr const char *names[]{"NEAREST_EXACT", "LINEAR", "CUBIC", "AREA", "LANCZOS4"};
            out << "    x = cv.resize(x, (" << w.width << ", " << w.height
                << "), interpolation=cv.INTER_" << names[int(w.sampling.method)] << ")\n";
        } else if (auto pad = std::get_if<pipe::Pad>(&op)) {
            constexpr const char *names[]{"CONSTANT", "REPLICATE", "REFLECT_101"};
            out << "    x = cv.copyMakeBorder(x, " << pad->top << ", "
                << w.height - input.height - pad->top << ", " << pad->left << ", "
                << w.width - input.width - pad->left << ", cv.BORDER_"
                << names[int(w.sampling.border)] << ", value=(";
            for (auto v : w.sampling.fill) {
                out << v << ",";
            }
            out << "))\n";
        } else if (auto f = std::get_if<pipe::Reflect>(&op)) {
            if (f->horizontal || f->vertical) {
                out << "    x = cv.flip(x, " << (f->horizontal ? (f->vertical ? -1 : 1) : 0)
                    << ")\n";
            }
        } else if (auto o = std::get_if<pipe::Orient>(&op)) {
            constexpr const char *expressions[]{"",
                                                "x",
                                                "cv.flip(x, 1)",
                                                "cv.flip(x, -1)",
                                                "cv.flip(x, 0)",
                                                "cv.transpose(x)",
                                                "cv.rotate(x, cv.ROTATE_90_CLOCKWISE)",
                                                "cv.flip(cv.transpose(x), -1)",
                                                "cv.rotate(x, cv.ROTATE_90_COUNTERCLOCKWISE)"};
            out << "    x = " << expressions[o->exif] << "\n";
        } else if (std::holds_alternative<pipe::Letterbox>(op)) {
            issues.push_back({id, "Letterbox requires the native rounded placement"});
        } else {
            issues.push_back({id, "Projective sampling requires the native pixel-center inverse"});
        }
    }

    void operator()(const Effect &e) {
        if (e.target) {
            auto a = input.format, b = *e.target;
            if (a == b) {
                return;
            }
            if (a > img::Format::bgra || b > img::Format::bgra) {
                issues.push_back(
                    {id, "Derived color spaces require native conversion conventions"});
                return;
            }
            constexpr const char *formats[]{"GRAY", "RGB", "BGR", "RGBA", "BGRA"};
            out << "    x = cv.cvtColor(x, cv.COLOR_" << formats[int(a)] << "2" << formats[int(b)]
                << ")\n";
            return;
        }
        std::visit(*this, e.operation);
    }

    void operator()(pipe::Color) { throw std::logic_error("Missing planned color target"); }

    void operator()(const pipe::Tone &t) {
        out << "    lut = np.array([";
        for (auto &curve : t.curves) {
            out << "[";
            for (auto v : curve) {
                out << int(v) << ",";
            }
            out << "],";
        }
        out << "], dtype=np.uint8)\n";
        if (input.channels() == 4 && t.curves.size() == 1) {
            out << "    lut = np.repeat(lut, 3, axis=0)\n";
        }
        if (input.channels() == 4) {
            out << "    lut = np.vstack((lut, np.arange(256, dtype=np.uint8)))\n";
        }
        out << "    x = cv.LUT(x, lut.T.copy().reshape(1, 256, -1))\n";
    }

    void operator()(pipe::Saturation s) {
        out << "    weights = np.array("
            << (input.format == img::Format::rgb ? "[.299, .587, .114]" : "[.114, .587, .299]")
            << ")\n"
            << "    x = cv.transform(x, (1 - " << s.factor << ") * weights + np.eye(3) * "
            << s.factor << ")\n";
    }

    void operator()(pipe::Blur b) {
        out << "    x = cv.GaussianBlur(x, (" << b.size << ", " << b.size << "), " << b.sigma
            << ")\n";
    }

    void operator()(pipe::Sharpen s) {
        out << "    blurred = cv.GaussianBlur(x, (" << s.size << ", " << s.size << "), " << s.sigma
            << ")\n"
            << "    x = cv.addWeighted(x, " << 1 + s.amount << ", blurred, " << -s.amount
            << ", 0)\n";
    }

    void operator()(pipe::Threshold t) {
        constexpr const char *flags[]{"", " | cv.THRESH_OTSU", " | cv.THRESH_TRIANGLE"};
        out << "    _, x = cv.threshold(x, " << t.cutoff << ", 255, cv.THRESH_BINARY"
            << (t.invert ? "_INV" : "") << flags[int(t.method)] << ")\n";
    }

    void operator()(pipe::Equalize) { out << "    x = cv.equalizeHist(x)\n"; }

    void operator()(pipe::Canny c) {
        out << "    x = cv.Canny(x, " << c.low << ", " << c.high << ", apertureSize=" << c.aperture
            << ", L2gradient=" << (c.l2 ? "True" : "False") << ")\n";
    }

    void operator()(pipe::Morphology m) {
        constexpr const char *shapes[]{"RECT", "CROSS", "ELLIPSE"};
        constexpr const char *ops[]{"ERODE",    "DILATE", "OPEN",    "CLOSE",
                                    "GRADIENT", "TOPHAT", "BLACKHAT"};
        out << "    kernel = cv.getStructuringElement(cv.MORPH_" << shapes[int(m.element)] << ", ("
            << m.width << ", " << m.height << "))\n"
            << "    x = cv.morphologyEx(x, cv.MORPH_" << ops[int(m.operation)]
            << ", kernel, iterations=" << m.iterations << ")\n";
    }

    void operator()(const pipe::Packing &p) {
        if (input.channels() == 1) {
            out << "    x = x[..., None]\n";
        }
        out << "    x = x[..., [";
        for (auto c : p.channels) {
            out << c.index << ",";
        }
        out << "]].astype(np.float32)\n    x *= np.array([";
        for (auto c : p.channels) {
            out << c.scale << ",";
        }
        out << "], dtype=np.float32)\n    x += np.array([";
        for (auto c : p.channels) {
            out << c.bias << ",";
        }
        out << "], dtype=np.float32)\n";
        if (p.axes == img::Axes::chw) {
            out << "    x = x.transpose(2, 0, 1)\n";
        }
    }
};
} // namespace

Code export_code(const Plan &plan, size_t limit) {
    Python emitter(plan.source());
    for (auto &stage : plan.stages()) {
        auto &step = plan.recipe().steps()[stage.index];
        emitter.id = step.id;
        emitter.out << "    # Stage " << step.id << "\n";
        std::visit(emitter, step.operation);
        emitter.input = stage.output;
        if (emitter.out.view().size() > limit) {
            throw std::length_error("Export byte limit");
        }
    }
    emitter.out << "    return np.ascontiguousarray(x)\n";
    if (emitter.out.view().size() > limit) {
        throw std::length_error("Export byte limit");
    }
    if (!emitter.issues.empty()) {
        return {{}, std::move(emitter.issues)};
    }
    return {std::move(emitter.out).str(), {}};
}

} // namespace didpix::apps::playground
