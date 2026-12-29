#include "coco.hpp"
#include <rapidjson/writer.h>
#include <algorithm>

namespace didpix::fmt::coco::detail {

namespace {

// Preflight uses the same encoder with an empty sink. It counts bytes without retaining the
// encoded document.
struct Output {
    using Ch = char;
    const Limits &limits;
    const io::Sink &sink;
    uint64_t *accepted;
    std::vector<std::byte> bytes = {};
    uint64_t total = 0;

    void Flush() {
        if (bytes.empty()) {
            return;
        }
        poll(limits);
        sink(bytes);
        if (accepted) {
            *accepted = total;
        }
        bytes.clear();
    }

    void Put(char c) {
        if (!(total % 4096)) {
            poll(limits);
        }
        limit(total >= limits.bytes);
        ++total;
        if (!sink) {
            return;
        }
        bytes.push_back(std::byte(c));
        if (bytes.size() >= std::min<size_t>(limits.chunk, 1u << 20)) {
            Flush();
        }
    }
};

using Encoding = rapidjson::UTF8<>;
using Writer = rapidjson::Writer<Output, Encoding, Encoding, rapidjson::CrtAllocator,
                                 rapidjson::kWriteValidateEncodingFlag>;

struct Encoder {
    Output &out;
    Writer writer;

    explicit Encoder(Output &output) : out(output), writer(output) {}

    void key(std::string_view k) {
        limit(k.size() > UINT32_MAX || k.size() > out.limits.token);
        if (!writer.Key(k.data(), rapidjson::SizeType(k.size()))) {
            throw Invalid(Fault::type, "JSON key");
        }
    }

    void string(const std::string &value) {
        limit(value.size() > UINT32_MAX || value.size() > out.limits.token);
        if (!writer.String(value.data(), rapidjson::SizeType(value.size()))) {
            throw Invalid(Fault::type, "UTF-8");
        }
    }

    void number(double value) {
        if (!writer.Double(value)) {
            throw Invalid(Fault::range, "number");
        }
    }

    void id(const char *k, Id v) {
        key(k);
        writer.Uint64(v);
    }

    void extra(const Fields &list) {
        for (auto &f : list) {
            key(f.name);
            if (!writer.RawValue(f.json.data(), f.json.size(), rapidjson::kObjectType)) {
                throw Invalid(Fault::syntax, f.name);
            }
        }
    }

    void box(geo::XYWH b) {
        key("bbox");
        writer.StartArray();
        number(b.x);
        number(b.y);
        number(b.w);
        number(b.h);
        writer.EndArray();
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
            writer.StartArray();
            for (auto &name : v.landmarks) {
                string(name);
            }
            writer.EndArray();
            key("skeleton");
            writer.StartArray();
            for (auto [a, b] : v.skeleton) {
                writer.StartArray();
                writer.Uint64(a);
                writer.Uint64(b);
                writer.EndArray();
            }
            writer.EndArray();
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
            writer.StartArray();
            for (auto &p : a.points) {
                number(p.point.x);
                number(p.point.y);
                number(p.third);
            }
            writer.EndArray();
        }
        if (auto r = std::get_if<Rle>(&a.segmentation)) {
            key("segmentation");
            writer.StartObject();
            key("size");
            writer.StartArray();
            writer.Uint(r->shape.height);
            writer.Uint(r->shape.width);
            writer.EndArray();
            key("counts");
            if (auto s = std::get_if<std::string>(&r->counts)) {
                string(*s);
            } else {
                writer.StartArray();
                for (auto n : std::get<rle::Counts>(r->counts)) {
                    writer.Uint64(n);
                }
                writer.EndArray();
            }
            extra(r->extra);
            writer.EndObject();
        } else if (auto parts = std::get_if<Parts>(&a.segmentation)) {
            key("segmentation");
            writer.StartArray();
            for (auto &part : *parts) {
                writer.StartArray();
                for (auto &p : part) {
                    number(p.x);
                    number(p.y);
                }
                writer.EndArray();
            }
            writer.EndArray();
        }
    }

    template <class T>
    void table(const char *name, const std::vector<T> &rows) {
        if (name) {
            key(name);
        }
        writer.StartArray();
        for (auto &v : rows) {
            poll(out.limits);
            writer.StartObject();
            auto start = out.total - 1;
            row(v);
            extra(v.extra);
            writer.EndObject();
            limit(out.total - start > out.limits.record);
        }
        writer.EndArray();
    }

    void run(const Dataset &dataset) {
        if (results(dataset.task)) {
            table(nullptr, dataset.annotations);
            return;
        }
        writer.StartObject();
        extra(dataset.metadata);
        if (!dataset.licenses.empty()) {
            table("licenses", dataset.licenses);
        }
        table("images", dataset.images);
        table("categories", dataset.categories);
        if (dataset.task == Task::panoptic) {
            table("annotations", dataset.panoptic);
        } else {
            table("annotations", dataset.annotations);
        }
        writer.EndObject();
    }
};

} // namespace

uint64_t emit(const Dataset &dataset, const Limits &limits, const io::Sink &sink,
              uint64_t *accepted) {
    poll(limits);
    if (!limits.chunk) {
        throw std::invalid_argument("Empty COCO output chunk");
    }
    Output out{limits, sink, accepted};
    if (sink) {
        out.bytes.reserve(std::min<size_t>(limits.chunk, 65536));
    }
    Encoder(out).run(dataset);
    out.Flush();
    poll(limits);
    return out.total;
}

} // namespace didpix::fmt::coco::detail
