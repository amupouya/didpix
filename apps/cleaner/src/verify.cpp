#include <didpix/apps/cleaner/verify.hpp>
#include <didpix/img/quality.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::cleaner {

namespace {

bool same(const ann::Geometry &a, const ann::Geometry &b) {
    if (a.index() != b.index()) {
        return false;
    }
    if (auto p = std::get_if<geo::XYXY>(&a)) {
        return *p == std::get<geo::XYXY>(b);
    }
    if (auto p = std::get_if<geo::Polys>(&a)) {
        return *p == std::get<geo::Polys>(b);
    }
    if (auto p = std::get_if<ann::Line>(&a)) {
        return *p == std::get<ann::Line>(b);
    }
    if (auto p = std::get_if<ann::Joints2>(&a)) {
        return std::ranges::equal(*p, std::get<ann::Joints2>(b), [](auto &x, auto &y) {
            return x.id == y.id && x.point == y.point;
        });
    }
    if (auto p = std::get_if<ann::Region>(&a)) {
        auto &q = std::get<ann::Region>(b);
        return p->kind == q.kind && p->segment == q.segment && p->cells == q.cells;
    }
    return false;
}

bool same(const pipe::Derived &a, const pipe::Derived &b) {
    auto &x = a.evidence.witness;
    auto &y = b.evidence.witness;
    return x.origin == y.origin && x.object == y.object && x.shape == y.shape &&
           x.revision == y.revision && x.category == y.category && x.anchor == y.anchor &&
           a.evidence.visibility == b.evidence.visibility && a.evidence.size == b.evidence.size &&
           a.fragments == b.fragments && a.outside == b.outside &&
           a.geometry.has_value() == b.geometry.has_value() &&
           (!a.geometry || same(*a.geometry, *b.geometry));
}

} // namespace

Check verify(const Corrected &expected, Output policy, std::span<const std::byte> encoded,
             const Readback &staged, media::Limits limits) {
    limits.checkpoint();
    validate(policy);
    if (expected.origin != staged.origin) {
        return {Issue::origin};
    }
    limits.check(staged.bytes.size(), 1, limits.encoded);
    if (!std::ranges::equal(encoded, staged.bytes)) {
        return {Issue::payload};
    }
    if (staged.labels.size() != expected.labels.size()) {
        return {Issue::count};
    }
    for (size_t i = 0; i < staged.labels.size(); ++i) {
        limits.checkpoint();
        if (!same(expected.labels[i], staged.labels[i])) {
            return {Issue::label, i};
        }
    }
    const media::EncodedImage reader(io::Reader(staged.bytes), limits);
    if (reader.format() != policy.codec.format) {
        return {Issue::format};
    }
    auto meta = media::metadata(reader);
    // JPEG encoders may generate an APP0 JFIF marker. Byte equality with the
    // fresh stream above also rejects any additional unrecognized segments.
    for (auto tag : meta.segments) {
        if (tag.tag != media::Tag::other) {
            return {Issue::metadata};
        }
    }
    auto image = media::decode_image(reader);
    auto &a = expected.image.info;
    auto &b = image.info;
    if (a.width != b.width || a.height != b.height || a.color != b.color || a.type != b.type) {
        return {Issue::extent};
    }
    auto db = img::psnr(expected.image.view(), image.view());
    bool ok = policy.codec.lossless ? std::isinf(db) : db >= *policy.min_db;
    return {ok ? Issue::none : Issue::pixels, {}, db};
}

} // namespace didpix::apps::cleaner
