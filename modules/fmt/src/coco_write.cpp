#include "coco.hpp"
#include <rapidjson/writer.h>
#include <algorithm>
namespace didpix::fmt::coco::detail {
namespace {
struct Output {
    using Ch = char;
    const Limits &l;
    const io::Sink &sink;
    uint64_t *accepted;
    std::vector<std::byte> bytes = {};
    uint64_t total = 0;
    void Flush() {
        if (bytes.empty()) {
            return;
        }
        poll(l);
        sink(bytes);
        if (accepted) {
            *accepted = total;
        }
        bytes.clear();
    }
    void Put(char c) {
        if (!(total % 4096)) {
            poll(l);
        }
        limit(total >= l.bytes);
        ++total;
        if (!sink) {
            return;
        }
        bytes.push_back(std::byte(c));
        if (bytes.size() >= std::min<size_t>(l.chunk, 1u << 20)) {
            Flush();
        }
    }
};
using Encoding = rapidjson::UTF8<>;
using Writer = rapidjson::Writer<Output, Encoding, Encoding, rapidjson::CrtAllocator,
                                 rapidjson::kWriteValidateEncodingFlag>;
struct Encoder {
    Output &out;
    Writer w;
    explicit Encoder(Output &output) : out(output), w(output) {}
    void key(std::string_view k) {
        limit(k.size() > UINT32_MAX || k.size() > out.l.token);
        if (!w.Key(k.data(), rapidjson::SizeType(k.size()))) {
            throw Invalid(Fault::type, "JSON key");
        }
    }
    void string(const std::string &value) {
        limit(value.size() > UINT32_MAX || value.size() > out.l.token);
        if (!w.String(value.data(), rapidjson::SizeType(value.size()))) {
            throw Invalid(Fault::type, "UTF-8");
        }
    }
    void number(double value) {
        if (!w.Double(value)) {
            throw Invalid(Fault::range, "number");
        }
    }
    void id(const char *k, Id v) {
        key(k);
        w.Uint64(v);
    }
    void extra(const Fields &list) {
        for (auto &f : list) {
            key(f.name);
            if (!w.RawValue(f.json.data(), f.json.size(), rapidjson::kObjectType)) {
                throw Invalid(Fault::syntax, f.name);
            }
        }
    }
    void box(geo::XYWH b) {
        key("bbox");
        w.StartArray();
        number(b.x);
        number(b.y);
        number(b.w);
        number(b.h);
        w.EndArray();
    }
    void row(const Image &v) {
        id("id", v.id);
        key("file_name");
        string(v.file);
        id("width", v.shape.width);
        id("height", v.shape.height);
        if (v.license) {
            id("license", *v.license);
        }
    }
    void row(const License &v) {
        id("id", v.id);
        key("name");
        string(v.name);
        key("url");
        string(v.url);
    }
    void row(const Category &v) {
        id("id", v.id);
        key("name");
        string(v.name);
        if (!v.landmarks.empty()) {
            key("keypoints");
            w.StartArray();
            for (auto &name : v.landmarks) {
                string(name);
            }
            w.EndArray();
            key("skeleton");
            w.StartArray();
            for (auto [a, b] : v.skeleton) {
                w.StartArray();
                w.Uint64(a);
                w.Uint64(b);
                w.EndArray();
            }
            w.EndArray();
        }
    }
    void row(const Segment &v) {
        id("id", v.id);
        id("category_id", v.category);
        id("area", v.area);
        box(v.box);
        id("iscrowd", v.crowd);
    }
    void row(const Panoptic &v) {
        id("image_id", v.image);
        key("file_name");
        string(v.file);
        table("segments_info", v.segments);
    }
    void row(const Annotation &a) {
        if (a.id) {
            id("id", *a.id);
        }
        id("image_id", a.image);
        id("category_id", a.category);
        if (a.box) {
            box(*a.box);
        }
        if (a.area) {
            key("area");
            number(*a.area);
        }
        if (a.score) {
            key("score");
            number(*a.score);
        }
        if (a.crowd) {
            id("iscrowd", *a.crowd);
        }
        if (a.visible) {
            id("num_keypoints", *a.visible);
        }
        if (!a.points.empty()) {
            key("keypoints");
            w.StartArray();
            for (auto &p : a.points) {
                number(p.point.x);
                number(p.point.y);
                number(p.third);
            }
            w.EndArray();
        }
        if (auto r = std::get_if<Rle>(&a.segmentation)) {
            key("segmentation");
            w.StartObject();
            key("size");
            w.StartArray();
            w.Uint(r->shape.height);
            w.Uint(r->shape.width);
            w.EndArray();
            key("counts");
            if (auto s = std::get_if<std::string>(&r->counts)) {
                string(*s);
            } else {
                w.StartArray();
                for (auto n : std::get<rle::Counts>(r->counts)) {
                    w.Uint64(n);
                }
                w.EndArray();
            }
            extra(r->extra);
            w.EndObject();
        } else if (auto parts = std::get_if<Parts>(&a.segmentation)) {
            key("segmentation");
            w.StartArray();
            for (auto &part : *parts) {
                w.StartArray();
                for (auto &p : part) {
                    number(p.x);
                    number(p.y);
                }
                w.EndArray();
            }
            w.EndArray();
        }
    }
    template <class T> void table(const char *name, const std::vector<T> &rows) {
        if (name) {
            key(name);
        }
        w.StartArray();
        for (auto &v : rows) {
            poll(out.l);
            w.StartObject();
            auto start = out.total - 1;
            row(v);
            extra(v.extra);
            w.EndObject();
            limit(out.total - start > out.l.record);
        }
        w.EndArray();
    }
    void run(const Dataset &d) {
        if (results(d.task)) {
            table(nullptr, d.annotations);
            return;
        }
        w.StartObject();
        extra(d.metadata);
        if (!d.licenses.empty()) {
            table("licenses", d.licenses);
        }
        table("images", d.images);
        table("categories", d.categories);
        if (d.task == Task::panoptic) {
            table("annotations", d.panoptic);
        } else {
            table("annotations", d.annotations);
        }
        w.EndObject();
    }
};
} // namespace
uint64_t emit(const Dataset &d, const Limits &l, const io::Sink &sink, uint64_t *accepted) {
    poll(l);
    if (!l.chunk) {
        throw std::invalid_argument("Empty COCO output chunk");
    }
    Output out{l, sink, accepted};
    if (sink) {
        out.bytes.reserve(std::min<size_t>(l.chunk, 65536));
    }
    Encoder(out).run(d);
    out.Flush();
    poll(l);
    return out.total;
}
} // namespace didpix::fmt::coco::detail
