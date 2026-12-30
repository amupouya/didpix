#include <didpix/apps/augmentor/export.hpp>

#include <sstream>
#include <iomanip>

namespace didpix::apps::augmentor {

namespace {
struct Writer {
    std::ostringstream text;
    std::vector<Blocker> issues;
    Source frame;

    explicit Writer(Source source) : frame(source) {
        text.imbue(std::locale::classic());
        text << std::setprecision(17);
        if (frame.dtype != img::DType::u8 || frame.format > img::Format::bgr) {
            issues.push_back({{}, "Only gray, RGB and BGR uint8 images are supported"});
        }
        text << "import albumentations as A\nimport cv2 as cv\nimport numpy as np\n\n"
                "if A.__version__ != '2.0.8':\n    raise RuntimeError('Expected albumentations "
                "2.0.8')\n\n"
                "transform = A.Compose([\n";
    }

    void flip(bool horizontal, bool vertical) {
        if (horizontal) {
            text << "    A.HorizontalFlip(p=1),\n";
        }
        if (vertical) {
            text << "    A.VerticalFlip(p=1),\n";
        }
    }

    void warp(data::Id stage, const Warp &w) {
        auto &op = w.operation;
        if (auto c = std::get_if<pipe::Crop>(&op)) {
            if (c->left < 0 || c->top < 0 || c->left > frame.width - w.width ||
                c->top > frame.height - w.height) {
                issues.push_back({stage, "Crop exceeds source"});
            } else {
                text << "    A.Crop(x_min=" << c->left << ", y_min=" << c->top
                     << ", x_max=" << c->left + w.width << ", y_max=" << c->top + w.height
                     << ", p=1),\n";
            }
        } else if (std::holds_alternative<pipe::Resize>(op)) {
            constexpr const char *names[]{"NEAREST_EXACT", "LINEAR", "CUBIC", "AREA", "LANCZOS4"};
            text << "    A.Resize(height=" << w.height << ", width=" << w.width
                 << ", interpolation=cv.INTER_" << names[int(w.sampling.method)] << ", p=1),\n";
        } else if (auto f = std::get_if<pipe::Reflect>(&op)) {
            if (frame.width != w.width || frame.height != w.height) {
                issues.push_back({stage, "Invalid flip extent"});
            }
            flip(f->horizontal, f->vertical);
        } else if (auto o = std::get_if<pipe::Orient>(&op)) {
            int e = o->exif;
            if (e < 1 || e > 8 || w.width != (e >= 5 ? frame.height : frame.width) ||
                w.height != (e >= 5 ? frame.width : frame.height)) {
                issues.push_back({stage, "Invalid EXIF orientation or extent"});
            } else {
                if (e >= 5) {
                    text << "    A.Transpose(p=1),\n";
                }
                flip(e == 2 || e == 3 || e == 6 || e == 7, e == 3 || e == 4 || e == 7 || e == 8);
            }
        } else if (auto pad = std::get_if<pipe::Pad>(&op)) {
            int left = pad->left, top = pad->top;
            if (w.sampling.border != img::Border::constant || left < 0 || top < 0 ||
                left > w.width - frame.width || top > w.height - frame.height) {
                issues.push_back({stage, "Expected fitting constant padding"});
            } else {
                text << "    A.Pad(padding=(" << left << ", " << top << ", "
                     << w.width - frame.width - left << ", " << w.height - frame.height - top
                     << "), fill=(";
                for (int c = 0; c < img::channels(frame.format); ++c) {
                    text << w.sampling.fill[c] << ",";
                }
                text << "), p=1),\n";
            }
        } else {
            issues.push_back({stage, "Native placement or projective sampling is required"});
        }
        frame.width = w.width;
        frame.height = w.height;
    }

    void effect(data::Id id, const Effect &effect) {
        if (effect.target == frame.format) {
            return;
        }
        if (frame.format == img::Format::rgb && effect.target == img::Format::gray) {
            text << "    A.ToGray(num_output_channels=1, p=1),\n";
            frame.format = img::Format::gray;
        } else {
            issues.push_back({id, "No validated photometric or color equivalent"});
        }
    }
};
} // namespace

Code export_code(const Replay &replay, size_t limit) {
    auto source = replay.sample().source();
    Writer w(source);
    for (auto &step : replay.steps()) {
        w.text << "    # Stage " << step.id << "\n";
        if (auto op = std::get_if<Warp>(&step.operation)) {
            w.warp(step.id, *op);
        } else {
            w.effect(step.id, std::get<Effect>(step.operation));
        }
        if (w.text.view().size() > limit) {
            throw std::length_error("Export byte limit");
        }
    }
    if (!w.issues.empty()) {
        return {{}, std::move(w.issues)};
    }
    w.text << "], bbox_params=A.BboxParams(format='pascal_voc', label_fields=['rows']))\n\n\n"
              "def apply(image, boxes=(), ids=()):\n"
              "    if image.dtype != np.uint8 or image.shape != ("
           << source.height << ", " << source.width;
    if (source.format != img::Format::gray) {
        w.text << ", 3";
    }
    w.text << "):\n        raise ValueError('Unexpected image layout')\n"
              "    if len(boxes) != len(ids) or len(ids) > 2**24:\n        raise "
              "ValueError('Invalid box identities')\n"
              "    result = transform(image=image, bboxes=boxes, rows=list(range(len(ids))))\n"
              "    pixels = result['image']\n";
    if (w.frame.format == img::Format::gray) {
        w.text << "    pixels = pixels.reshape(" << w.frame.height << ", " << w.frame.width
               << ")\n";
    }
    w.text << "    return pixels, result['bboxes'], [ids[int(i)] for i in result['rows']]\n";
    if (w.text.view().size() > limit) {
        throw std::length_error("Export byte limit");
    }
    return {std::move(w.text).str(), {}};
}

} // namespace didpix::apps::augmentor
