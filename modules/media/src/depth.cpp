#include <didpix/media/depth.hpp>
#include <didpix/media/array.hpp>
#include <didpix/media/image.hpp>
#include <didpix/media/tiff.hpp>
#include <algorithm>
#include <cstring>

namespace didpix::media {

namespace {

using tensor::DType;

std::array<double, 4> describe(const DepthModel &m) {
    if (auto p = std::get_if<scene::Metric>(&m)) {
        return {1, p->meters_per_unit, 0, 0};
    }
    if (auto p = std::get_if<scene::Disparity>(&m)) {
        return {2, p->focal_px, p->baseline_m, p->pixels_per_unit};
    }
    return {};
}

DepthModel parse(const std::array<double, 4> &m) {
    if (m == std::array<double, 4>{}) {
        return scene::Relative{};
    }
    if (m[0] == 1 && m[2] == 0 && m[3] == 0) {
        return scene::Metric{m[1]};
    }
    if (m[0] == 2) {
        return scene::Disparity{m[1], m[2], m[3]};
    }
    throw Corrupt("Unknown depth model");
}

void validate(const DepthFrame &frame, const Limits &limits) {
    auto d = frame.view();
    // A zero-area window validates the scene contract without unprojecting pixels.
    scene::read_depth(d, {{0, 0, 0}, {0, 0, 1}}, {}, limits.stop);
    auto n = limits.check(d.raw.layout().bytes(d.raw.dtype()), 1, limits.decoded);
    n += limits.check(frame.valid.size(), 1, limits.decoded - n);
    n += limits.check(frame.confidence.size(), sizeof(float), limits.decoded - n);
    if (frame.color) {
        auto v = frame.color->rgb.read();
        auto &s = v.layout().shape();
        if (s.size() != 3 || !s[0] || !s[1] || s[2] != 3 ||
            (v.dtype() != DType::u8 && v.dtype() != DType::u16)) {
            throw Corrupt("Expected RGB8 or RGB16");
        }
        limits.check(v.storage().size(), 1, limits.decoded - n);
    }
    if (std::ranges::any_of(frame.valid, [](auto x) { return x > 1; }) ||
        std::ranges::any_of(frame.confidence, [](auto x) { return !(x >= 0 && x <= 1); })) {
        throw Corrupt("Invalid depth validity or confidence");
    }
}

template <class T>
void plane(Arrays &arrays, const char *key, const tensor::Shape &shape, DType type,
           std::vector<T> &out) {
    if (auto node = arrays.extract(key)) {
        auto v = node.mapped().read();
        if (v.dtype() != type || v.layout().shape() != shape || !v.layout().compact()) {
            throw Corrupt("Invalid auxiliary depth plane");
        }
        auto bytes = v.flat();
        out.resize(bytes.size() / sizeof(T));
        if (!bytes.empty()) {
            std::memcpy(out.data(), bytes.data(), bytes.size());
        }
    }
}

} // namespace

scene::Depth DepthFrame::view() const & {
    scene::Depth d{source, raw.read(), model};
    auto &s = d.raw.layout().shape();
    if (s.size() != 2 || !s[0] || !s[1]) {
        throw Corrupt("Expected a nonempty HW depth image");
    }
    const auto pixels = s[0] * s[1];
    if (!valid.empty()) {
        if (valid.size() != pixels) {
            throw Corrupt("Depth mask shape mismatch");
        }
        d.valid.emplace(std::span(valid), std::array<size_t, 3>{1, s[0], s[1]});
    }
    if (!confidence.empty()) {
        if (confidence.size() != pixels) {
            throw Corrupt("Confidence shape mismatch");
        }
        d.confidence.emplace(std::span(confidence), std::array<size_t, 2>{s[0], s[1]});
    }
    return d;
}

DepthFrame read_depth_plane(io::Reader input, scene::Source source, DepthModel model, size_t page,
                            const Limits &limits) {
    auto format = probe(input, limits);
    if (page && format != Format::tiff) {
        throw std::out_of_range("Single depth plane");
    }
    auto decode = [&]() -> tensor::Tensor {
        if (format == Format::npy) {
            return npy(input, limits);
        }
        if (format == Format::png) {
            return decode_image(input, limits).pixels;
        }
        if (format == Format::tiff) {
            Tiff file(input, limits);
            auto info = file.page(page);
            return file.read(page, {0, 0, info.width, info.height}, limits.decoded).pixels;
        }
        throw Unsupported("Expected PNG, TIFF or NPY depth");
    };
    DepthFrame out{source, decode(), model};
    validate(out, limits);
    return out;
}

DepthFrame read_depth(io::Reader input, const Limits &limits) {
    auto arrays = read_npz(input, limits);
    auto id = field<uint64_t, 3>(arrays, "source");
    auto model = parse(field<double, 4>(arrays, "model"));
    auto node = arrays.extract("raw");
    if (!node) {
        throw Corrupt("Missing depth measurements");
    }
    DepthFrame out{{id[0], id[1], id[2]}, std::move(node.mapped()), model};
    auto v = out.raw.read();
    plane(arrays, "valid", v.layout().shape(), DType::u8, out.valid);
    plane(arrays, "confidence", v.layout().shape(), DType::f32, out.confidence);
    if (auto rgb = arrays.extract("rgb")) {
        auto c = field<uint64_t, 3>(arrays, "color_source");
        out.color.emplace(ColorSample{{c[0], c[1], c[2]}, std::move(rgb.mapped())});
        arrays.erase("color_source");
    }
    if (arrays.size() != 2) {
        throw Unsupported("Unrecognized depth field");
    }
    validate(out, limits);
    return out;
}

Bytes encode_depth(const DepthFrame &frame, const Limits &limits) {
    validate(frame, limits);
    auto s = frame.source;
    std::array id{s.scene, s.sensor, s.sample};
    auto m = describe(frame.model);
    auto v = frame.raw.read();
    std::vector<NamedArray> entries{field("source", id), field("model", m), {"raw", v}};
    auto layout = tensor::Layout(v.layout().shape());
    if (!frame.valid.empty()) {
        entries.push_back({"valid", {std::as_bytes(std::span(frame.valid)), DType::u8, layout}});
    }
    if (!frame.confidence.empty()) {
        entries.push_back(
            {"confidence", {std::as_bytes(std::span(frame.confidence)), DType::f32, layout}});
    }
    std::array<uint64_t, 3> cid{};
    if (frame.color) {
        auto c = frame.color->source;
        cid = {c.scene, c.sensor, c.sample};
        entries.push_back(field("color_source", cid));
        entries.push_back({"rgb", frame.color->rgb.read()});
    }
    return encode_npz(entries, limits);
}

} // namespace didpix::media
