#include <didpix/predict/local.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <unordered_set>

namespace didpix::predict {
namespace {
constexpr auto f32 = tensor::DType::f32;

void require(bool ok, const char *why) {
    if (!ok) {
        throw std::invalid_argument(why);
    }
}

struct Axes {
    const char *input, *output, *auxiliary = nullptr;
};

Axes axes(Task task) {
    switch (task) {
    case Task::classes:
        return {"NHWC", "NC"};
    case Task::vocabulary:
        return {"NHWC", "NC", "CF"};
    case Task::elements:
        return {"PF", "PC"};
    case Task::planes:
        return {"NHWC", "KHW"};
    case Task::voxels:
        return {"ZYX", "ZYX"};
    case Task::pose2:
        return {"NHWC", "JF"};
    case Task::pose3:
        return {"PF", "JF"};
    case Task::cuboids:
        return {"PF", "BF"};
    case Task::encoder:
        return {"NHWC", "NHWF"};
    case Task::decoder:
        return {"NHWF", "KHW", "NHWC"};
    }
    throw std::invalid_argument("Unknown local task");
}

void dimensions(const LocalSpec &s) {
    const auto &x = s.input.shape;
    const auto &y = s.output.shape;
    switch (s.task) {
    case Task::vocabulary:
        require(s.auxiliary->shape[0] == y[1], "Wrong vocabulary size");
        [[fallthrough]];
    case Task::classes:
    case Task::elements:
        require(x[0] == y[0], "Prediction cardinality mismatch");
        break;
    case Task::decoder:
        require(s.auxiliary->shape == tensor::Shape{1, x[1], x[2], 4}, "Invalid guidance grid");
        [[fallthrough]];
    case Task::planes:
    case Task::encoder:
        require(x[0] == 1 && x[1] == y[1] && x[2] == y[2] && (s.task != Task::encoder || y[0] == 1),
                "Unsupported spatial alignment");
        break;
    case Task::voxels:
        require(x == y, "Voxel grid changed");
        break;
    case Task::pose2:
        require(x[0] == 1 && y[1] == 3, "Expected XY and confidence");
        break;
    case Task::pose3:
        require(y[1] == 4, "Expected XYZ and confidence");
        break;
    case Task::cuboids:
        require(y[1] == 9 || y[1] == 12, "Invalid cuboid fields");
        break;
    }
}

size_t bytes(const PortSpec &p) {
    for (auto extent : p.shape) {
        require(extent && extent <= UINT32_MAX, "Invalid task extent");
    }
    return tensor::Layout(p.shape).bytes(f32);
}

Matrix matrix(const tensor::Tensor &t) {
    const auto view = t.read();
    const auto &shape = view.layout().shape();
    return {shape[0], shape[1], false, view.flat()};
}

void check_rank(const LocalSpec &spec, size_t count, const Classes &classes, size_t top) {
    const auto &shape = spec.output.shape;
    require(count == shape[0] && classes.size() == shape[1] && top, "Invalid class mapping");
}

void validate_cut(Cut cut) {
    (void)probability(cut.threshold, Activation::probability);
    (void)probability(0, cut.activation);
}
} // namespace

Local::Local(model::Session &session, LocalSpec spec)
    : session_(session), spec_(std::move(spec)), input_bytes_(bytes(spec_.input)),
      output_bytes_(bytes(spec_.output)) {
    const auto &s = spec_;
    const auto &id = session.identity();
    const auto &sig = session.signature();
    const auto layout = axes(s.task);
    require(bool(s.features) == (s.task == Task::decoder) &&
                (!s.features || (!s.features->encoder.empty() && !s.features->profile.empty())),
            "Invalid feature source declaration");
    require(s.digest == id.digest && s.files == id.files && !s.digest.empty(),
            "Model or external weights changed");
    require(s.input.meaning.axes == layout.input && s.output.meaning.axes == layout.output &&
                bool(s.auxiliary) == bool(layout.auxiliary),
            "Invalid task axes or input count");
    std::vector<Meaning> inputs{s.input.meaning};
    if (s.auxiliary) {
        require(s.auxiliary->meaning.axes == layout.auxiliary, "Invalid auxiliary axes");
        inputs.push_back(s.auxiliary->meaning);
        const auto extra = bytes(*s.auxiliary);
        if (extra > SIZE_MAX - input_bytes_) {
            throw std::length_error("Combined task inputs overflow");
        }
        input_bytes_ += extra;
    }
    const auto contract = describe(sig, inputs, {&s.output.meaning, 1});
    require(contract.outputs == id.roles, "Session output role mismatch");
    model::Symbols symbols;
    auto match = [&](const PortSpec &input) {
        model::match(sig.inputs()[sig.input(input.meaning.name)], f32, input.shape, symbols);
    };
    match(s.input);
    if (s.auxiliary) {
        match(*s.auxiliary);
    }
    model::match(sig.outputs().front(), f32, s.output.shape, symbols);
    dimensions(s);
}

void Local::check(Task expected, const LocalLimits &limits) const {
    require(spec_.task == expected, "Incompatible local task");
    tensor::checkpoint(limits.io.stop);
    if (input_bytes_ > limits.io.inputs || output_bytes_ > limits.io.outputs) {
        throw std::length_error("Task exceeds model I/O budget");
    }
}

tensor::Tensor Local::pack(Pixels pixels, const LocalLimits &limits) const {
    const auto &s = spec_.input.shape;
    require(pixels.images.size() == s[0] && pixels.channels.size() == s[3],
            "Unexpected image batch or channel count");
    for (const auto &image : pixels.images) {
        require(image.format() == pixels.format && size_t(image.rows()) == s[1] &&
                    size_t(image.cols()) == s[2],
                "Image profile mismatch");
    }
    tensor::Tensor input(f32, s, limits.io.inputs);
    img::prepare(pixels.images, input.write(), img::Axes::hwc, pixels.channels, limits.io.stop);
    return input;
}

tensor::Tensor Local::execute(tensor::View input, const LocalLimits &limits,
                              std::optional<tensor::View> extra) const {
    auto result = invoke(input, limits, extra, {});
    return std::get<tensor::Tensor>(std::move(result.data));
}

model::Product Local::invoke(tensor::View input, const LocalLimits &limits,
                             std::optional<tensor::View> extra,
                             std::optional<tensor::Writable> output) const {
    require(input.layout().shape() == spec_.input.shape && input.dtype() == f32 &&
                bool(extra) == bool(spec_.auxiliary),
            "Incorrect local input");
    std::vector<model::Input> inputs;
    inputs.reserve(extra ? 2 : 1);
    inputs.push_back({spec_.input.meaning.name, std::move(input)});
    if (extra) {
        require(extra->layout().shape() == spec_.auxiliary->shape && extra->dtype() == f32,
                "Incorrect auxiliary input");
        inputs.push_back({spec_.auxiliary->meaning.name, std::move(*extra)});
    }
    const model::Output target{spec_.output.meaning.name, spec_.output.shape, output};
    auto result = model::run(session_, inputs, {&target, 1}, limits.io);
    return std::move(result.outputs.front());
}

std::vector<Label> Local::classify(Pixels pixels, std::span<const uint64_t> ids,
                                   const Classes &classes, size_t top,
                                   std::optional<Vocabulary> terms, LocalLimits limits) const {
    check(terms ? Task::vocabulary : Task::classes, limits);
    check_rank(spec_, ids.size(), classes, top);
    std::optional<tensor::View> extra;
    if (terms) {
        require(terms->terms.size() == classes.size() && terms->vectors.dtype() == f32 &&
                    terms->vectors.layout().shape() == spec_.auxiliary->shape,
                "Vocabulary mismatch");
        std::unordered_set<std::string_view> unique;
        for (const auto &name : terms->terms) {
            require(!name.empty() && unique.insert(name).second, "Ambiguous vocabulary");
        }
        extra = terms->vectors;
    }
    auto input = pack(pixels, limits);
    auto output = execute(input.read(), limits, extra);
    return predict::classify(matrix(output), ids, classes, top, limits.records, limits.io.stop);
}

std::vector<Label> Local::elements(tensor::View features, std::span<const uint64_t> ids,
                                   const Classes &classes, size_t top, LocalLimits limits) const {
    check(Task::elements, limits);
    check_rank(spec_, ids.size(), classes, top);
    auto output = execute(features, limits);
    return predict::classify(matrix(output), ids, classes, top, limits.records, limits.io.stop);
}

std::vector<Landmark<geo::Point2>> Local::pose2(Pixels pixels, const ann::Skeleton &skeleton,
                                                const pipe::Path &path, double threshold,
                                                LocalLimits limits) const {
    check(Task::pose2, limits);
    const auto &s = spec_.input.shape;
    require(path.output().width == s[2] && path.output().height == s[1] &&
                skeleton.points().size() == spec_.output.shape[0],
            "Unexpected pose source");
    (void)probability(threshold, Activation::probability);
    if (skeleton.points().size() > limits.records) {
        throw std::length_error("Joint limit");
    }
    auto input = pack(pixels, limits);
    auto output = execute(input.read(), limits);
    return joints(matrix(output), skeleton, path, threshold);
}

std::vector<Landmark<geo::Point3>> Local::pose3(tensor::View features,
                                                const ann::Skeleton &skeleton,
                                                const geo::Pose &pose, double threshold,
                                                LocalLimits limits) const {
    check(Task::pose3, limits);
    require(skeleton.points().size() == spec_.output.shape[0], "Unexpected skeleton");
    (void)probability(threshold, Activation::probability);
    if (skeleton.points().size() > limits.records) {
        throw std::length_error("Joint limit");
    }
    auto output = execute(features, limits);
    return joints(matrix(output), skeleton, pose, threshold);
}

std::vector<Volume> Local::cuboids(tensor::View features, const Classes &classes,
                                   const geo::Pose &pose, Anchor anchor, LocalLimits limits) const {
    check(Task::cuboids, limits);
    require(anchor == Anchor::center || anchor == Anchor::lower_z, "Invalid cuboid anchor");
    auto output = execute(features, limits);
    return volumes(matrix(output), classes, pose, anchor, limits.records, limits.io.stop);
}

std::vector<mask::Runs> Local::masks(tensor::View input, std::optional<tensor::View> extra, Cut cut,
                                     const LocalLimits &limits) const {
    const auto &s = spec_.output.shape;
    const bool volume = spec_.task == Task::voxels;
    const size_t count = volume ? 1 : s[0];
    if (count > limits.records) {
        throw std::length_error("Mask plane limit");
    }
    const mask::Shape shape{uint32_t(s[2]), uint32_t(s[1]), volume ? uint32_t(s[0]) : 1};
    // Bind the final float storage directly. No dense copy or unaligned type punning.
    std::vector<float> scores(output_bytes_ / sizeof(float));
    tensor::Writable dest(std::as_writable_bytes(std::span(scores)), f32, tensor::Layout(s));
    (void)invoke(input, limits, extra, dest);
    std::vector<mask::Runs> out;
    out.reserve(count);
    const auto cells = scores.size() / count;
    cut.max_runs = std::min(cut.max_runs, limits.records);
    for (size_t i = 0; i < count; ++i) {
        out.push_back(
            segment(std::span(scores).subspan(i * cells, cells), shape, cut, limits.io.stop));
        cut.max_runs -= out.back().spans().size();
    }
    return out;
}

std::vector<mask::Runs> Local::planes(Pixels pixels, Cut cut, LocalLimits limits) const {
    check(Task::planes, limits);
    validate_cut(cut);
    auto input = pack(pixels, limits);
    return masks(input.read(), {}, cut, limits);
}

mask::Runs Local::voxels(tensor::View grid, Cut cut, LocalLimits limits) const {
    check(Task::voxels, limits);
    validate_cut(cut);
    auto result = masks(grid, {}, cut, limits);
    return std::move(result.front());
}

std::shared_ptr<const tensor::Tensor> Local::encode(Pixels pixels, Embedding &cache, const Key &key,
                                                    LocalLimits limits) const {
    check(Task::encoder, limits);
    require(key.encoder == spec_.digest && !key.profile.empty(), "Encoder key mismatch");
    if (auto hit = cache.lookup(key)) {
        const auto view = hit->read();
        require(view.layout().shape() == spec_.output.shape && view.dtype() == f32,
                "Invalid cached embedding");
        return hit;
    }
    auto input = pack(pixels, limits);
    auto features = std::make_shared<const tensor::Tensor>(execute(input.read(), limits));
    tensor::checkpoint(limits.io.stop);
    cache.replace(key, features);
    return features;
}
} // namespace didpix::predict
