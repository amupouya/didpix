#include "cvat.hpp"
#include <libxml/xmlwriter.h>
#include <libxml/chvalid.h>
#include <charconv>
#include <memory>

namespace didpix::fmt::cvat::detail {

namespace {

const xmlChar *xml(const char *s) {
    return reinterpret_cast<const xmlChar *>(s);
}

template <typename T>
auto decimal(T value) {
    std::array<char, 64> bytes{};
    auto [end, ec] = std::to_chars(bytes.data(), bytes.data() + bytes.size() - 1, value);
    if (ec != std::errc{}) {
        throw Invalid("number");
    }
    *end = 0;
    return bytes;
}

/// Keep exceptions inside the C callback and count only successful deliveries.
/// The dry run uses this same byte path without retaining a second document.
struct Output {
    const Limits &limits;
    const io::Sink &sink;
    uint64_t *accepted;
    uint64_t bytes = 0;
    std::exception_ptr error = {};
    bool discard = false;

    static int send(void *ptr, const char *data, int n) noexcept {
        auto &self = *static_cast<Output *>(ptr);
        if (self.error || self.discard || n <= 0) {
            return n;
        }
        try {
            limit(uint64_t(n) > self.limits.bytes - self.bytes);
            auto view = std::as_bytes(std::span(data, size_t(n)));
            while (!view.empty()) {
                poll(self.limits);
                auto part = view.first(std::min(view.size(), self.limits.chunk));
                if (self.sink) {
                    self.sink(part);
                }
                self.bytes += part.size();
                if (self.accepted) {
                    *self.accepted = self.bytes;
                }
                view = view.subspan(part.size());
            }
        } catch (...) {
            self.error = std::current_exception();
        }
        return n;
    }
};

class Writer {
    Output &out;
    std::unique_ptr<xmlTextWriter, decltype(&xmlFreeTextWriter)> w{nullptr, xmlFreeTextWriter};

    void ok(int code) {
        if (out.error) {
            std::rethrow_exception(out.error);
        }
        if (code < 0) {
            throw Invalid("XML output");
        }
    }

    const xmlChar *text(const std::string &value) {
        limit(value.size() > out.limits.text || value.size() > INT_MAX);
        auto p = xml(value.c_str());
        for (size_t offset = 0; offset < value.size();) {
            int len = int(value.size() - offset);
            int c = xmlGetUTF8Char(p + offset, &len);
            if (c < 0 || !xmlIsCharQ(c) || len <= 0) {
                throw Invalid("XML character");
            }
            offset += size_t(len);
        }
        return p;
    }

    void start(const char *k) { ok(xmlTextWriterStartElement(w.get(), xml(k))); }

    void end() { ok(xmlTextWriterEndElement(w.get())); }

    void attr(const char *k, const std::string &v) {
        ok(xmlTextWriterWriteAttribute(w.get(), xml(k), text(v)));
    }

    template <class T>
    void attr(const char *k, T v) {
        auto a = decimal(+v);
        limit(View(a.data()).size() > out.limits.text);
        ok(xmlTextWriterWriteAttribute(w.get(), xml(k), xml(a.data())));
    }

    template <class T>
    void opt(const char *k, const std::optional<T> &v) {
        if (v) {
            attr(k, *v);
        }
    }

    void extras(const Fields &f) {
        for (auto &[key, v] : f) {
            if (key == "xmlns" || xmlValidateNCName(text(key), 0) != 0) {
                throw Invalid("XML field name");
            }
            attr(key.c_str(), v);
        }
    }

    void attributes(const Fields &f) {
        for (auto &[key, v] : f) {
            start("attribute");
            attr("name", key);
            ok(xmlTextWriterWriteString(w.get(), text(v)));
            end();
        }
    }

    void shape(const Shape &s) {
        size_t index = 0;
        poll(out.limits);
        start(kinds[size_t(s.kind)].data());
        if (!s.label.empty()) {
            attr("label", s.label);
        }
        opt("source", s.source);
        opt("frame", s.frame);
        opt("group_id", s.group);
        opt("outside", s.outside);
        opt("occluded", s.occluded);
        opt("keyframe", s.keyframe);
        opt("rotation", s.rotation);
        opt("z_order", s.z);
        if (auto b = std::get_if<geo::XYXY>(&s.geometry)) {
            attr("xtl", b->x1);
            attr("ytl", b->y1);
            attr("xbr", b->x2);
            attr("ybr", b->y2);
        } else if (auto e = std::get_if<Ellipse>(&s.geometry)) {
            attr("cx", e->center.x);
            attr("cy", e->center.y);
            attr("rx", e->right_top.x);
            attr("ry", e->right_top.y);
        } else if (auto p = std::get_if<Points>(&s.geometry)) {
            std::string pairs;
            for (auto point : *p) {
                if (!(index++ % 2048)) {
                    poll(out.limits);
                }
                if (!pairs.empty()) {
                    pairs += ';';
                }
                pairs += decimal(point.x).data();
                pairs += ',';
                pairs += decimal(point.y).data();
                limit(pairs.size() > out.limits.text);
            }
            attr("points", pairs);
        } else if (auto m = std::get_if<Mask>(&s.geometry)) {
            auto [a, b] = m->crop;
            attr("left", a.x);
            attr("top", a.y);
            attr("width", b.x - a.x);
            attr("height", b.y - a.y);
            std::string counts;
            for (auto n : m->counts) {
                if (!(index++ % 2048)) {
                    poll(out.limits);
                }
                if (!counts.empty()) {
                    counts += ',';
                }
                counts += decimal(n).data();
                limit(counts.size() > out.limits.text);
            }
            attr("rle", counts);
        }
        extras(s.extra);
        attributes(s.attributes);
        for (auto &e : s.elements) {
            shape(e);
        }
        end();
    }

public:
    explicit Writer(Output &output) : out(output) {
        if (!out.limits.chunk) {
            throw std::invalid_argument("Empty CVAT chunk");
        }
        auto buf = xmlOutputBufferCreateIO(Output::send, nullptr, &out, nullptr);
        if (!buf) {
            throw std::bad_alloc();
        }
        w.reset(xmlNewTextWriter(buf));
        if (!w) {
            xmlOutputBufferClose(buf);
            throw std::bad_alloc();
        }
    }

    ~Writer() { out.discard = true; }

    void write(const Document &d) {
        poll(out.limits);
        start("annotations");
        ok(xmlTextWriterWriteElement(w.get(), xml("version"), xml("1.1")));
        ok(xmlTextWriterWriteRaw(w.get(), xml(d.header.metadata.c_str())));
        for (auto &record : d.records) {
            poll(out.limits);
            if (auto img = std::get_if<Image>(&record)) {
                start("image");
                attr("id", img->id);
                attr("name", img->name);
                attr("width", img->extent.width);
                attr("height", img->extent.height);
                extras(img->extra);
                for (auto &s : img->shapes) {
                    shape(s);
                }
            } else {
                auto &t = std::get<Track>(record);
                start("track");
                attr("id", t.id);
                attr("label", t.label);
                opt("source", t.source);
                opt("group_id", t.group);
                extras(t.extra);
                attributes(t.attributes);
                for (auto &s : t.keys) {
                    shape(s);
                }
            }
            end();
        }
        end();
        ok(xmlTextWriterEndDocument(w.get()));
        ok(xmlTextWriterFlush(w.get()));
        w.reset();
        ok(0);
    }
};

} // namespace

uint64_t emit(const Document &document, const Limits &limits, const io::Sink &sink,
              uint64_t *accepted) {
    Output output{limits, sink, accepted};
    Writer(output).write(document);
    return output.bytes;
}

} // namespace didpix::fmt::cvat::detail
