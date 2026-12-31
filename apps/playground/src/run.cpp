#include <didpix/apps/playground/run.hpp>

#include <cstring>

namespace didpix::apps::playground {

namespace {

Record execute(const Step &step, Spec spec, img::View source, tensor::Writable dest,
               std::stop_token stop) {
    Record record{step.id, spec};
    if (auto w = std::get_if<Warp>(&step.operation)) {
        record.placement = pipe::transform(source, {dest, spec.format}, w->operation, w->sampling,
                                           pipe::Plane::color, stop);
    } else if (auto e = std::get_if<Effect>(&step.operation)) {
        record.cutoff = pipe::effect(source, {dest, spec.format}, e->operation, stop);
    } else {
        pipe::pack({&source, 1}, dest, std::get<pipe::Packing>(step.operation), stop);
    }
    return record;
}

void checkpoint(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw data::Cancelled();
    }
}

} // namespace

Result::Result(const Plan &p, data::Ref ref)
    : recipe_(p.recipe()), spec_(p.output()), source_(ref) {}

tensor::View Result::view() const & {
    return {bytes_, spec_.dtype, tensor::Layout(spec_.layout().shape)};
}

img::View Result::image() const & {
    if (spec_.axes) {
        throw std::logic_error("Packed tensors have no implicit image format");
    }
    return {view(), spec_.format};
}

Result run(const Plan &plan, Original original, const Inspect &inspect, std::stop_token stop) {
    checkpoint(stop);
    auto current = original.image;
    if (describe(current) != plan.source()) {
        throw std::invalid_argument("Source differs from prepared image signature");
    }
    Result result(plan, original.ref);
    auto steps = plan.recipe().steps();
    auto stages = plan.stages();
    result.records_.reserve(stages.size());
    std::array<std::vector<std::byte>, 2> buffers;
    for (size_t i = 0; i < buffers.size(); ++i) {
        buffers[i].resize(plan.blocks()[i]);
    }
    if (stages.empty()) {
        // An identity result still owns the original logical rows, excluding padding.
        for (int y = 0; y < current.rows(); ++y) {
            checkpoint(stop);
            auto row = current.row(y);
            std::memcpy(buffers[0].data() + y * row.size(), row.data(), row.size());
        }
    }
    for (size_t i = 0; i < stages.size(); ++i) {
        checkpoint(stop);
        auto &stage = stages[i];
        auto spec = stage.output;
        auto &slot = buffers[i % 2];
        auto layout = spec.layout();
        const auto size = layout.bytes();
        if (i + 1 == stages.size() && slot.size() > size) {
            // The input lives in the other slot. Retire this intermediate before
            // writing the owned result so a thumbnail cannot pin a full frame.
            std::vector<std::byte>().swap(slot);
            slot.resize(size);
        }
        tensor::Writable dest{std::span(slot).first(size), spec.dtype,
                              tensor::Layout(std::move(layout.shape))};
        result.records_.push_back(execute(steps[stage.index], spec, current, dest, stop));
        if (inspect) {
            inspect(result.records_.back(), dest.read());
        }
        if (i + 1 < stages.size()) {
            current = img::View(dest.read(), spec.format);
        }
    }
    checkpoint(stop);
    result.bytes_ = std::move(buffers[stages.empty() ? 0 : (stages.size() - 1) % 2]);
    return result;
}

} // namespace didpix::apps::playground
