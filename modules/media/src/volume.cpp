#include <didpix/media/volume.hpp>
#include <didpix/media/array.hpp>
#include <cstring>

namespace didpix::media {

namespace {

using tensor::DType;

// Each serialized run occupies four consecutive uint32 columns. Direct byte views require a
// packed record with no padding.
static_assert(sizeof(mask::Run) == 4 * sizeof(uint32_t) && std::is_trivially_copyable_v<mask::Run>);

NamedArray rows(std::string name, const mask::Runs &runs) {
    auto spans = runs.spans();
    return {std::move(name), {std::as_bytes(spans), DType::u32, tensor::Layout({spans.size(), 4})}};
}

mask::Runs runs(tensor::View data, mask::Shape shape, Limits &budget) {
    const auto &s = data.layout().shape();
    if (data.dtype() != DType::u32 || s.size() != 2 || s[1] != 4 || !data.layout().compact()) {
        throw Corrupt("Expected uint32 occupancy rows");
    }
    budget.records -= budget.check(s[0], 1, budget.records);
    std::vector<mask::Run> out(s[0]);
    auto bytes = data.flat();
    if (!bytes.empty()) {
        std::memcpy(out.data(), bytes.data(), bytes.size());
    }
    return mask::Runs(shape, std::move(out));
}

GridInfo metadata(const Arrays &arrays) {
    auto id = field<uint64_t, 3>(arrays, "source");
    auto frame = field<uint64_t, 2>(arrays, "frame");
    auto shape = field<uint64_t, 3>(arrays, "shape");
    auto t = field<double, 11>(arrays, "transform");
    if (frame[1] > 1 || shape[0] > UINT32_MAX || shape[1] > UINT32_MAX || shape[2] > UINT32_MAX) {
        throw Corrupt("Invalid volume grid");
    }
    return {{id[0], id[1], id[2]},
            {frame[0], t[0], static_cast<geo::Hand>(frame[1])},
            {uint32_t(shape[0]), uint32_t(shape[1]), uint32_t(shape[2])},
            {t[1], t[2], t[3]},
            {t[4], t[5], t[6]},
            {t[7], t[8], t[9], t[10]}};
}

} // namespace

VolumeFile::VolumeFile(GridInfo info, std::optional<tensor::Tensor> data,
                       std::optional<scene::Occupancy> o)
    : info_(info), data_(std::move(data)),
      view_(info.source, info.frame, {info.shape, info.origin, info.spacing, info.orientation},
            values(), std::move(o)) {}

std::optional<tensor::View> VolumeFile::values() const & {
    if (data_) {
        return data_->read();
    }
    return {};
}

VolumeFile read_volume(io::Reader input, const Limits &limits) {
    auto arrays = read_npz(input, limits);
    auto info = metadata(arrays);
    std::optional<tensor::Tensor> data;
    if (auto node = arrays.extract("values")) {
        data.emplace(std::move(node.mapped()));
    }
    std::optional<scene::Occupancy> occupancy;
    if (auto known = arrays.extract("known")) {
        auto occupied = arrays.extract("occupied");
        if (!occupied) {
            throw Corrupt("Missing occupied rows");
        }
        mask::Shape shape{info.shape.x, info.shape.y, info.shape.z};
        auto budget = limits;
        occupancy.emplace(scene::Occupancy{runs(known.mapped().read(), shape, budget),
                                           runs(occupied.mapped().read(), shape, budget)});
    }
    if (arrays.size() != 4) {
        throw Unsupported("Unrecognized volume field");
    }
    return VolumeFile(info, std::move(data), std::move(occupancy));
}

Bytes encode_volume(const VolumeFile &file, const Limits &limits) {
    auto &g = file.info();
    std::array source{g.source.scene, g.source.sensor, g.source.sample};
    std::array frame{g.frame.id, uint64_t(g.frame.hand)};
    std::array<uint64_t, 3> shape{g.shape.x, g.shape.y, g.shape.z};
    auto q = g.orientation.quaternion();
    std::array transform{g.frame.meters_per_unit,
                         g.origin.x,
                         g.origin.y,
                         g.origin.z,
                         g.spacing.x,
                         g.spacing.y,
                         g.spacing.z,
                         q[0],
                         q[1],
                         q[2],
                         q[3]};
    std::vector<NamedArray> entries{field("source", source), field("frame", frame),
                                    field("shape", shape), field("transform", transform)};
    if (auto v = file.values()) {
        entries.push_back({"values", *v});
    }
    if (auto &o = file.view().occupancy()) {
        auto n = limits.check(o->known.spans().size(), 1, limits.records);
        limits.check(o->occupied.spans().size(), 1, limits.records - n);
        entries.push_back(rows("known", o->known));
        entries.push_back(rows("occupied", o->occupied));
    }
    return encode_npz(entries, limits);
}

} // namespace didpix::media
