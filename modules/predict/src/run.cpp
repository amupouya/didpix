#include <didpix/predict/run.hpp>
#include <didpix/img/pack.hpp>
#include <didpix/model/invocation.hpp>

#include <cmath>
#include <climits>
#include <algorithm>
#include <stdexcept>

namespace didpix::predict {
namespace {
using Type = tensor::DType;
using Clock = std::chrono::steady_clock;

void calibration(const std::optional<pipe::Quantization> &q, bool decode) {

    if (!q) {
        return;
    }
    if (q->decode != decode || q->scales.empty() || (!q->axis && q->scales.size() != 1) ||
        (!q->zeros.empty() && q->zeros.size() != q->scales.size())) {
        throw std::invalid_argument("Inconsistent quantization");
    }
    for (double scale : q->scales) {
        if (!std::isfinite(scale) || scale <= 0) {
            throw std::invalid_argument("Invalid quantization scale");
        }
    }
}

void numeric(Type type, const std::optional<pipe::Quantization> &q, bool decode) {
    if (type == Type::boolean || type == Type::u64 || type == Type::i64 ||
        (type < Type::f16) != q.has_value()) {
        throw std::invalid_argument("Explicit quantization required for integer ports only");
    }
    calibration(q, decode);
}

tensor::Shape shape(const Recipe &r, size_t count) {
    const auto c = r.packing.channels.size();
    if (r.packing.axes == img::Axes::chw) {
        return {count, c, r.size.height, r.size.width};
    }
    return {count, r.size.height, r.size.width, c};
}

void validate_head(const Recipe &r, const Classes &classes, const model::Port *out) {
    const auto &h = r.detector.head;
    if ((h.final && r.activation != Activation::probability) ||
        (h.normalized_to &&
         (h.normalized_to->width != r.size.width || h.normalized_to->height != r.size.height))) {
        throw std::invalid_argument("Inconsistent detection scores or coordinate units");
    }
    const auto fields = (h.format == Format::rotated ? 5u : 4u) +
                        (h.final ? 2 : classes.size() + h.objectness.has_value());
    if (out) {
        const auto &dim = out->shape->at(r.detector.transposed ? 1 : 2);
        if (fields < dim.min || fields > dim.max) {
            throw std::invalid_argument("Wrong detection field count");
        }
    }
    // Validate the same head rules as the decoder, without a model invocation.
    (void)detect(Matrix({}, 0, fields), h, classes);
}

struct Prepared {
    std::vector<Prediction> predictions;
    std::vector<uint64_t> ids;
};

std::optional<tensor::Quant> coefficients(const std::optional<pipe::Quantization> &q) {
    if (!q) {
        return {};
    }
    return tensor::Quant{q->scales, q->zeros, q->axis};
}

// Build the exact decoding order once. Only unordered batches need a
// separate sorted copy to reject nonadjacent duplicates before packing.
std::vector<uint64_t> request_ids(std::span<const Request> batch, img::Format format,
                                  std::stop_token stop) {
    std::vector<uint64_t> ids;
    ids.reserve(batch.size());
    bool ordered = true;
    const auto dtype = batch.front().image.dtype();
    for (const auto &item : batch) {
        tensor::checkpoint(stop);
        if (item.image.format() != format || item.image.dtype() != dtype) {
            throw std::invalid_argument("Unexpected pixel format");
        }
        ordered = ordered && (ids.empty() || ids.back() < item.id);
        ids.push_back(item.id);
    }
    if (!ordered) {
        auto sorted = ids;
        std::ranges::sort(sorted);
        if (std::ranges::adjacent_find(sorted) != sorted.end()) {
            throw std::invalid_argument("Duplicate request");
        }
    }
    return ids;
}

Prepared prepare(const Recipe &r, std::span<const Request> batch, size_t limit,
                 const tensor::Writable &dest, std::stop_token stop) {
    limit -= dest.flat().size();
    std::optional<tensor::Tensor> scratch;
    std::vector<Prediction> predictions;
    predictions.reserve(batch.size());
    auto ids = request_ids(batch, r.format, stop);
    const auto width = static_cast<int>(r.size.width), height = static_cast<int>(r.size.height);
    // The packer consumes each resized frame before requesting the next one.
    // Even mixed crop sizes therefore need at most one scratch image.
    auto next = [&](size_t index) {
        const auto &item = batch[index];
        const geo::Extent2 frame{uint32_t(item.image.cols()), uint32_t(item.image.rows())};
        const auto &w = item.crop;
        auto view = w ? item.image.roi(w->x, w->y, w->width, w->height) : item.image;
        std::vector<pipe::MapStep> steps;
        if (w) {
            steps.push_back(
                {1, pipe::crop_map(frame, {uint32_t(w->width), uint32_t(w->height)}, w->x, w->y)});
        }
        if (view.cols() != width || view.rows() != height) {
            if (!scratch) {
                scratch.emplace(
                    view.dtype(),
                    tensor::Shape{r.size.height, r.size.width, size_t(img::channels(r.format))},
                    limit);
            }
            img::Writable resized(scratch->write(), r.format);
            pipe::Warp warp =
                r.letterbox ? pipe::Warp{pipe::Letterbox{}} : pipe::Warp{pipe::Resize{}};
            steps.push_back(
                {2, pipe::transform(view, resized, warp, r.sampling, pipe::Plane::color, stop)});
            view = resized.read();
        }
        predictions.push_back(
            {item.id, item.tile, pipe::Path(item.origin, frame, std::move(steps)), {}});
        return view;
    };
    img::pack_batch(dest, r.format, r.packing.axes, r.packing.channels, next,
                    coefficients(r.encode), stop);
    return {std::move(predictions), std::move(ids)};
}

void interpretation(const Recipe &p, const model::Identity &runtime) {
    if (runtime.digest != p.digest || runtime.files != p.files || p.digest.empty() ||
        p.input.name.empty() || p.input.role.empty() || p.output.name.empty() ||
        p.output.role.empty() || runtime.roles.size() != 1 ||
        !runtime.roles.contains(p.output.name) ||
        runtime.roles.at(p.output.name) != p.output.role || p.detector.name != p.output.name ||
        p.detector.role != p.output.role ||
        p.output.axes != (p.detector.transposed ? "BFN" : "BNF") ||
        (p.packing.axes != img::Axes::chw && p.packing.axes != img::Axes::hwc) ||
        p.input.axes != (p.packing.axes == img::Axes::chw ? "NCHW" : "NHWC")) {
        throw std::invalid_argument("Conflicting session or detector interpretation");
    }
    if (!p.size.width || !p.size.height || p.size.width > INT_MAX || p.size.height > INT_MAX ||
        p.packing.channels.empty() || p.packing.channels.size() > 4) {
        throw std::invalid_argument("Invalid image dimensions");
    }
    for (auto c : p.packing.channels) {
        if (c.index < 0 || c.index >= img::channels(p.format) || !std::isfinite(c.scale) ||
            !std::isfinite(c.bias)) {
            throw std::invalid_argument("Invalid image channel");
        }
    }
}
} // namespace

geo::XYXY Prediction::support() const noexcept {
    const auto steps = path.steps();
    if (!steps.empty() && steps.front().placement.source) {
        return *steps.front().placement.source;
    }
    const auto frame = path.input();
    return {0, 0, double(frame.width), double(frame.height)};
}

void validate(Profile &profile, const ann::Schema &schema) {
    if (profile.classes.version() != schema.version()) {
        throw std::invalid_argument("Changed class schema");
    }
    const auto &r = profile.recipe;
    interpretation(r, profile.runtime);
    Classes classes(schema, r.channels, r.activation);
    validate_head(r, classes, nullptr);
    calibration(r.encode, false);
    calibration(r.decode, true);
    profile.classes = std::move(classes);
}

Worker::Worker(model::Session &s, Recipe r, const ann::Schema &schema)
    : session_(s), recipe_(std::move(r)), classes_(schema, recipe_.channels, recipe_.activation) {
    const auto &p = recipe_;
    const auto &sig = s.signature();
    (void)describe(sig, {&p.input, 1}, {&p.output, 1});
    interpretation(p, s.identity());
    numeric(*sig.inputs().front().dtype, p.encode, false);
    numeric(*sig.outputs().front().dtype, p.decode, true);
    validate_head(p, classes_, &sig.outputs().front());
}

Difference difference(const Trace &a, const Trace &b, bool output, Tolerance tolerance,
                      std::stop_token stop) {
    return tensor::compare((output ? a.output : a.input).read(),
                           (output ? b.output : b.input).read(), tolerance, stop);
}

namespace {

tensor::View bind_input(std::optional<tensor::Tensor> &slot, Type type, tensor::Shape dimensions,
                        size_t limit) {
    if (slot) {
        auto view = slot->read();
        if (view.dtype() == type && view.layout().shape() == dimensions) {
            if (view.storage().size() > limit) {
                throw std::length_error("Detector input exceeds workspace limit");
            }
            return view;
        }
    }
    // emplace retires the previous shape before allocating the next one.
    return slot.emplace(type, std::move(dimensions), limit).read();
}

Execution execute(std::optional<tensor::Tensor> &pixels, const Worker &w,
                  std::span<const Request> batch, Budget budget, std::stop_token stop) {
    if (batch.empty() || batch.size() > budget.items) {
        throw std::length_error("Invalid detector batch size");
    }
    tensor::checkpoint(stop);
    const auto begin = Clock::now();
    auto &session = w.session();
    const auto &r = w.recipe();
    const auto &input = session.signature().inputs().front();
    const model::Input binding{
        input.name, bind_input(pixels, *input.dtype, shape(r, batch.size()), budget.workspace)};
    model::Invocation call(session, {&binding, 1}, {}, {budget.workspace, budget.output, stop});
    const auto &resolved = call.outputs().front().shape;
    if (resolved.empty() || resolved.front() != batch.size()) {
        throw std::invalid_argument("Detector requires a resolved output batch");
    }
    if (const auto &q = r.decode;
        q && q->axis && resolved.at(tensor::axis(*q->axis, resolved.size())) != q->scales.size()) {
        throw std::invalid_argument("Output quantization does not match model axes");
    }
    auto ready = prepare(r, batch, budget.workspace, pixels->write(), stop);
    const auto dispatch = Clock::now();
    auto result = call.execute();
    const auto finish = Clock::now();
    auto images = decode(result, ready.ids, r.detector, w.classes(), coefficients(r.decode), stop);
    for (size_t i = 0; i < images.size(); ++i) {
        auto &item = ready.predictions[i];
        item.regions = restore(item.path, item.tile, images[i].detections, stop);
    }
    Execution out{std::move(ready.predictions), dispatch - begin, finish - dispatch,
                  Clock::now() - finish, result.cold};
    if (budget.capture) {
        out.trace.emplace(std::move(*pixels),
                          std::move(std::get<tensor::Tensor>(result.outputs.front().data)));
        pixels.reset();
    }
    return out;
}
} // namespace

Execution run(const Worker &worker, std::span<const Request> batch, Budget budget,
              std::stop_token stop) {
    std::optional<tensor::Tensor> pixels;
    return execute(pixels, worker, batch, budget, stop);
}

Execution run_with(Workspace &workspace, const Worker &worker, std::span<const Request> batch,
                   Budget budget, std::stop_token stop) {
    if (workspace.active_.test_and_set(std::memory_order_acquire)) {
        throw std::logic_error("Detector workspace is busy");
    }

    struct Release {
        std::atomic_flag &active;

        ~Release() { active.clear(std::memory_order_release); }
    } release{workspace.active_};

    return execute(workspace.pixels_, worker, batch, budget, stop);
}
} // namespace didpix::predict
