#include <didpix/apps/probe/profile.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::probe {

namespace {
using Type = tensor::DType;
constexpr uint64_t format = 1;

void validate_profile(const tensor::View &source, const Capture &reference, uint64_t version,
                      tensor::Tolerance t, const media::Limits &limits) {
    if (!version || !std::isfinite(t.absolute) || !std::isfinite(t.relative) || t.absolute < 0 ||
        t.relative < 0 || t.equal_nan) {
        throw std::invalid_argument("Invalid profile revision or tolerance");
    }
    validate(reference);
    validate({source, Site::input});
    auto room = limits.decoded;
    for (auto ptr : {&source, &reference.values}) {
        const auto &v = *ptr;
        room -= limits.check(v.layout().size(), tensor::width(v.dtype()), room);
        if (tensor::stats(v, limits.stop).finite != v.layout().size()) {
            throw std::invalid_argument("Nonfinite calibration evidence");
        }
    }
}

// NPY has no portable bfloat16 descriptor. Preserve the bits as unsigned
// words with a separate tag, so the media reader still handles byte order.
tensor::View stored(tensor::View v) {
    if (v.dtype() == Type::bf16) {
        return {v.storage(), Type::u16, v.layout()};
    }
    return v;
}

tensor::View original(tensor::View v, bool bf16) {
    if (!bf16) {
        return v;
    }
    if (v.dtype() != Type::u16) {
        throw media::Corrupt("Invalid bfloat16 payload");
    }
    return {v.storage(), Type::bf16, v.layout()};
}
} // namespace

Profile::Profile(tensor::Tensor s, tensor::Tensor v, uint64_t r, tensor::Tolerance t, bool a,
                 bool b)
    : source_(std::move(s)), reference_(std::move(v)), revision_(r), tolerance_(t), source_bf16_(a),
      reference_bf16_(b) {}

tensor::View Profile::source() const & {
    return original(source_.read(), source_bf16_);
}

tensor::View Profile::reference() const & {
    return original(reference_.read(), reference_bf16_);
}

media::Bytes freeze(tensor::View source, Capture c, uint64_t revision, tensor::Tolerance t,
                    media::Limits limits) {
    validate_profile(source, c, revision, t, limits);
    std::array<uint64_t, 4> meta{format, revision, source.dtype() == Type::bf16,
                                 c.values.dtype() == Type::bf16};
    std::array policy{t.absolute, t.relative};
    std::array arrays{media::field("pixelprobe", meta), media::field("tolerance", policy),
                      media::NamedArray{"source", stored(source)},
                      media::NamedArray{"reference", stored(c.values)}};
    limits.check(sizeof(meta) + sizeof(policy), 1,
                 limits.decoded - source.layout().bytes(source.dtype()) -
                     c.values.layout().bytes(c.values.dtype()));
    return media::encode_npz(arrays, limits);
}

Profile restore(std::span<const std::byte> bytes, media::Limits limits) {
    limits.records = std::min<size_t>(4, limits.records);
    auto arrays = media::read_npz(io::Reader(bytes), limits);
    auto meta = media::field<uint64_t, 4>(arrays, "pixelprobe");
    auto t = media::field<double, 2>(arrays, "tolerance");
    if (meta[0] != format) {
        throw media::Unsupported("PixelProbe archive version");
    }
    if (meta[2] > 1 || meta[3] > 1 || !arrays.contains("source") || !arrays.contains("reference")) {
        throw media::Corrupt("Invalid PixelProbe fields");
    }
    Profile result(std::move(arrays.at("source")), std::move(arrays.at("reference")), meta[1],
                   {t[0], t[1]}, meta[2], meta[3]);
    validate_profile(result.source(), {result.reference(), Site::input}, result.revision(),
                     result.tolerance(), limits);
    return result;
}

} // namespace didpix::apps::probe
