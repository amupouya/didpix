#include <didpix/predict/batch.hpp>
#include <didpix/tensor/size.hpp>

#include <algorithm>
#include <stdexcept>

namespace didpix::predict {
std::vector<Image> decode(const model::Result &result, std::span<const uint64_t> ids,
                          const Detector &detector, const Classes &classes,
                          std::optional<tensor::Quant> quant, std::stop_token stop) {
    auto it = std::ranges::find(result.outputs, detector.name, &model::Product::name);
    if (detector.name.empty() || detector.role.empty() || it == result.outputs.end() ||
        it->role != detector.role ||
        std::ranges::find(it + 1, result.outputs.end(), detector.name, &model::Product::name) !=
            result.outputs.end()) {
        throw std::invalid_argument("Ambiguous detector output");
    }
    auto view = it->read();
    const auto &shape = view.layout().shape();
    if (shape.size() != 3 || shape[0] != ids.size()) {
        throw std::invalid_argument("Detector batch mismatch");
    }
    auto rows = shape[detector.transposed ? 2 : 1], fields = shape[detector.transposed ? 1 : 2];
    if (!fields) {
        throw std::invalid_argument("Empty detection fields");
    }
    if (ids.empty()) {
        return {};
    }
    tensor::checkpoint(stop);
    std::vector<float> scratch;
    std::span<const std::byte> data;
    if (!quant && view.dtype() == tensor::DType::f32 && view.layout().compact()) {
        data = view.flat();
    } else {
        const auto bytes = tensor::compact_size(shape).bytes(tensor::DType::f32);
        if (bytes > detector.max_scratch_bytes) {
            throw std::length_error("Decode workspace limit");
        }
        scratch.resize(bytes / sizeof(float));
        unpack(view, scratch, quant, stop);
        data = std::as_bytes(std::span(scratch));
    }
    std::vector<Image> images;
    images.reserve(ids.size());
    const auto image_bytes = data.size() / ids.size();
    auto remaining = detector.max_detections;
    for (auto id : ids) {
        tensor::checkpoint(stop);
        auto detections = detect(Matrix(rows, fields, detector.transposed, data.first(image_bytes)),
                                 detector.head, classes, remaining, stop);
        remaining -= detections.size();
        images.push_back({id, std::move(detections)});
        data = data.subspan(image_bytes);
    }
    return images;
}
} // namespace didpix::predict
