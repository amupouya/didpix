#include "coco.hpp"
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
#include <algorithm>
#include <set>
#include <cmath>

namespace didpix::fmt::coco::detail {

namespace {

using Json = rapidjson::Value;
using View = std::string_view;

struct Parser {
    const Index &index;
    const Row &row;
    const Limits &limits;
    size_t left;

    [[noreturn]] void fail(Fault f, View key) const {
        throw Invalid(f, std::string(key), index.revision(), row.range.offset(),
                      row.id ? row.id : row.image);
    }

    const Json &field(const Json &obj, const char *key) const {
        if (!obj.IsObject()) {
            fail(Fault::type, key);
        }
        auto it = obj.FindMember(key);
        if (it == obj.MemberEnd()) {
            fail(Fault::missing, key);
        }
        return it->value;
    }

    std::string text(const Json &v, View key) const {
        if (!v.IsString()) {
            fail(Fault::type, key);
        }
        limit(v.GetStringLength() > limits.token);
        return {v.GetString(), v.GetStringLength()};
    }

    std::string file(const Json &obj) const {
        auto name = text(field(obj, "file_name"), "file_name");
        try {
            (void)relative_path(name);
        } catch (const std::invalid_argument &) {
            fail(Fault::range, "file_name");
        }
        return name;
    }

    Id integer(const Json &v, View key) const {
        if (!v.IsUint64()) {
            fail(Fault::type, key);
        }
        return v.GetUint64();
    }

    double real(const Json &v, View key) const {
        if (!v.IsNumber() || !std::isfinite(v.GetDouble())) {
            fail(Fault::type, key);
        }
        return v.GetDouble();
    }

    bool crowd(const Json &v) const {
        auto n = integer(v, "iscrowd");
        if (n > 1) {
            fail(Fault::range, "iscrowd");
        }
        return n == 1;
    }

    Json::ConstArray array(const Json &v, View key) const {
        if (!v.IsArray()) {
            fail(Fault::type, key);
        }
        limit(v.Size() > limits.values);
        return v.GetArray();
    }

    geo::XYWH box(const Json &v) const {
        auto a = array(v, "bbox");
        if (a.Size() != 4) {
            fail(Fault::shape, "bbox");
        }
        geo::XYWH b{real(a[0], "bbox"), real(a[1], "bbox"), real(a[2], "bbox"), real(a[3], "bbox")};
        if (b.w < 0 || b.h < 0) {
            fail(Fault::range, "bbox");
        }
        return b;
    }

    Fields extras(const Json &obj, std::initializer_list<View> known) {
        Fields out;
        for (auto &it : obj.GetObject()) {
            View key(it.name.GetString(), it.name.GetStringLength());
            if (std::ranges::find(known, key) != known.end()) {
                continue;
            }
            limit(key.size() > left);
            left -= key.size();
            rapidjson::StringBuffer buffer;
            rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
            if (!it.value.Accept(writer)) {
                fail(Fault::type, key);
            }
            limit(buffer.GetSize() > left);
            left -= buffer.GetSize();
            out.push_back({std::string(key), {buffer.GetString(), buffer.GetSize()}});
        }
        return out;
    }

    Category category(const Json &obj) {
        Category c{*row.id, text(field(obj, "name"), "name")};
        if (c.name.empty()) {
            fail(Fault::range, "name");
        }
        if (obj.HasMember("keypoints")) {
            auto a = array(obj["keypoints"], "keypoints");
            limit(a.Size() > limits.vertices);
            c.landmarks.reserve(a.Size());
            std::set<View> seen;
            for (auto &v : a) {
                c.landmarks.push_back(text(v, "keypoints"));
                if (c.landmarks.back().empty() || !seen.insert(c.landmarks.back()).second) {
                    fail(Fault::duplicate, "keypoints");
                }
            }
        }
        if (obj.HasMember("skeleton")) {
            for (auto &e : array(obj["skeleton"], "skeleton")) {
                auto pair = array(e, "skeleton");
                if (pair.Size() != 2) {
                    fail(Fault::shape, "skeleton");
                }
                auto a = integer(pair[0], "skeleton"), b = integer(pair[1], "skeleton");
                if (!a || !b || a == b || a > c.landmarks.size() || b > c.landmarks.size()) {
                    fail(Fault::dangling, "skeleton");
                }
                c.skeleton.push_back({size_t(a), size_t(b)});
            }
        }
        c.extra = extras(obj, {"id", "name", "keypoints", "skeleton"});
        return c;
    }

    Segmentation segmentation(const Json &v, mask::Shape shape) {
        if (v.IsArray()) {
            Parts parts;
            size_t remaining = limits.vertices;
            for (auto &ring : v.GetArray()) {
                poll(limits);
                auto a = array(ring, "segmentation");
                if (a.Size() < 6 || a.Size() % 2) {
                    fail(Fault::shape, "segmentation");
                }
                limit(a.Size() / 2 > remaining);
                remaining -= a.Size() / 2;
                auto &part = parts.emplace_back();
                part.reserve(a.Size() / 2);
                for (unsigned i = 0; i < a.Size(); i += 2) {
                    if (!(i % 4096)) {
                        poll(limits);
                    }
                    part.push_back({real(a[i], "x"), real(a[i + 1], "y")});
                }
            }
            return parts;
        }
        auto dims = array(field(v, "size"), "size");
        if (dims.Size() != 2 || integer(dims[0], "height") != shape.height ||
            integer(dims[1], "width") != shape.width) {
            fail(Fault::shape, "segmentation.size");
        }
        auto &counts = field(v, "counts");
        Rle r{shape, {}};
        if (counts.IsString()) {
            r.counts = text(counts, "counts");
        } else {
            auto a = array(counts, "counts");
            auto &out = std::get<rle::Counts>(r.counts);
            out.reserve(a.Size());
            for (auto &x : a) {
                if (!(out.size() % 2048)) {
                    poll(limits);
                }
                out.push_back(integer(x, "counts"));
            }
        }
        auto opts = rle::Limits{.counts = limits.values,
                                .runs = limits.runs,
                                .bytes = limits.record,
                                .stop = limits.stop};
        try {
            std::visit([&](auto &data) { (void)rle::inspect(data, r.shape, opts); }, r.counts);
        } catch (const std::invalid_argument &) {
            fail(Fault::shape, "segmentation.counts");
        }
        r.extra = extras(v, {"size", "counts"});
        return r;
    }

    void points(const Json &obj, Annotation &a) {
        auto v = array(field(obj, "keypoints"), "keypoints");
        limit(v.Size() / 3 > limits.vertices);
        if (!v.Size() || v.Size() % 3 || v.Size() / 3 != index.category(a.category).joints) {
            fail(Fault::shape, "keypoints");
        }
        a.points.reserve(v.Size() / 3);
        size_t visible = 0;
        for (unsigned j = 0; j < v.Size(); j += 3) {
            if (!(j % 3072)) {
                poll(limits);
            }
            auto t = real(v[j + 2], "keypoints[2]");
            if (index.task() == Task::keypoints && t != 0 && t != 1 && t != 2) {
                fail(Fault::range, "visibility");
            }
            visible += t != 0;
            a.points.push_back({{real(v[j], "x"), real(v[j + 1], "y")}, t});
        }
        if (obj.HasMember("num_keypoints")) {
            if (integer(obj["num_keypoints"], "num_keypoints") != visible) {
                fail(Fault::shape, "num_keypoints");
            }
            a.visible = visible;
        } else if (index.task() == Task::keypoints) {
            fail(Fault::missing, "num_keypoints");
        }
    }

    Annotation annotation(const Json &obj) {
        Annotation a{*row.image, *row.category, row.id};
        auto task = index.task();
        if (obj.HasMember("bbox")) {
            a.box = box(obj["bbox"]);
        }
        if (obj.HasMember("area")) {
            a.area = real(obj["area"], "area");
            if (*a.area < 0) {
                fail(Fault::range, "area");
            }
        }
        if (obj.HasMember("iscrowd")) {
            a.crowd = crowd(obj["iscrowd"]);
        }
        if (obj.HasMember("score")) {
            a.score = real(obj["score"], "score");
        }
        if (results(task) && !a.score) {
            fail(Fault::missing, "score");
        }
        if (obj.HasMember("segmentation")) {
            a.segmentation = segmentation(obj["segmentation"], index.image(a.image).shape);
        }
        if (task == Task::keypoints || task == Task::poses) {
            points(obj, a);
        } else if (obj.HasMember("keypoints") || obj.HasMember("num_keypoints")) {
            fail(Fault::task, "keypoints");
        }
        if (obj.HasMember("segments_info")) {
            fail(Fault::task, "segments_info");
        }
        if ((task == Task::boxes || task == Task::instances || task == Task::keypoints) && !a.box) {
            fail(Fault::missing, "bbox");
        }
        if (task == Task::masks && !std::holds_alternative<Rle>(a.segmentation)) {
            fail(Fault::task, "segmentation");
        }
        a.extra = extras(obj, {"id", "image_id", "category_id", "area", "bbox", "score", "iscrowd",
                               "segmentation", "keypoints", "num_keypoints"});
        return a;
    }

    Panoptic panoptic(const Json &obj) {
        Panoptic p{*row.image, file(obj), {}};
        auto a = array(field(obj, "segments_info"), "segments_info");
        limit(a.Size() > limits.segments);
        auto shape = index.image(p.image).shape;
        uint64_t remaining = mask::cells(shape);
        std::set<Id> ids;
        for (auto &v : a) {
            poll(limits);
            auto id = integer(field(v, "id"), "segment.id");
            if (!id || id > 0xffffff) {
                fail(Fault::range, "segment.id");
            }
            if (!ids.insert(id).second) {
                fail(Fault::duplicate, "segment.id");
            }
            auto category = integer(field(v, "category_id"), "segment.category_id");
            auto area = integer(field(v, "area"), "segment.area");
            auto b = box(field(v, "bbox"));
            if (std::trunc(b.x) != b.x || std::trunc(b.y) != b.y || std::trunc(b.w) != b.w ||
                std::trunc(b.h) != b.h) {
                fail(Fault::bounds, "segment.bbox");
            }
            if (!area || area > remaining || area > b.w * b.h) {
                fail(Fault::area, "segment.area");
            }
            remaining -= area;
            if (!geo::validate(b, geo::XYXY{0, 0, double(shape.width), double(shape.height)})
                     .in_bounds.value_or(false)) {
                fail(Fault::bounds, "segment.bbox");
            }
            p.segments.push_back({id, category, area, b, crowd(field(v, "iscrowd")),
                                  extras(v, {"id", "category_id", "area", "bbox", "iscrowd"})});
        }
        p.extra = extras(obj, {"image_id", "file_name", "segments_info"});
        return p;
    }

    Record parse(View bytes) {
        if (row.table == Table::metadata) {
            limit(bytes.size() > limits.extensions);
            return Field{row.name, std::string(bytes)};
        }
        // Only this indexed row is materialized. The SAX pass already
        // bounded depth, lexical length and values for this revision.
        rapidjson::Document obj;
        obj.Parse<rapidjson::kParseFullPrecisionFlag | rapidjson::kParseValidateEncodingFlag |
                  rapidjson::kParseIterativeFlag>(bytes.data(), bytes.size());
        if (obj.HasParseError() || !obj.IsObject()) {
            fail(Fault::syntax, "record");
        }
        switch (row.table) {
        case Table::images:
            return Image{*row.id, file(obj), index.image(*row.id).shape, row.license,
                         extras(obj, {"id", "file_name", "width", "height", "license"})};
        case Table::categories:
            return category(obj);
        case Table::licenses:
            return License{*row.id, text(field(obj, "name"), "name"),
                           text(field(obj, "url"), "url"), extras(obj, {"id", "name", "url"})};
        case Table::annotations:
            if (index.task() == Task::panoptic) {
                return panoptic(obj);
            }
            return annotation(obj);
        default:
            fail(Fault::type, "table");
        }
    }
};

} // namespace

Record parse_row(const Index &index, const Row &row, std::string_view bytes, const Limits &limits) {
    return Parser{index, row, limits, limits.extensions}.parse(bytes);
}

} // namespace didpix::fmt::coco::detail
