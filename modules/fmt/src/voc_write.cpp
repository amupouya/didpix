#include "voc_reader.hpp"
#include <libxml/xmlwriter.h>

namespace didpix::fmt::voc::detail {
namespace {
struct Writer {
    const Limits &l;
    size_t remaining;
    std::unique_ptr<xmlBuffer, decltype(&xmlBufferFree)> buffer{xmlBufferCreate(), xmlBufferFree};
    std::unique_ptr<xmlTextWriter, decltype(&xmlFreeTextWriter)> w{nullptr, xmlFreeTextWriter};
    explicit Writer(const Limits &limits) : l(limits), remaining(l.extensions) {
        if (!buffer) {
            throw std::bad_alloc();
        }
        w.reset(xmlNewTextWriterMemory(buffer.get(), 0));
        if (!w) {
            throw std::bad_alloc();
        }
    }
    void check(int status) const {
        if (status < 0) {
            throw Invalid("XML writer");
        }
        const auto size = xmlBufferLength(buffer.get());
        limit(size < 0 || size_t(size) > l.bytes);
    }
    void open(const char *tag) { check(xmlTextWriterStartElement(w.get(), BAD_CAST tag)); }
    void close() { check(xmlTextWriterEndElement(w.get())); }
    void value(const char *tag, const std::string &s) {
        limit(s.size() > l.text || s.size() > l.bytes);
        if (s.find('\0') != s.npos || trim(s) != s || !xmlCheckUTF8(BAD_CAST s.c_str()) ||
            std::ranges::any_of(
                s, [](unsigned char c) { return c < 32 && c != '\n' && c != '\t' && c != '\r'; })) {
            throw Invalid(tag);
        }
        check(xmlTextWriterWriteElement(w.get(), BAD_CAST tag, BAD_CAST s.c_str()));
    }
    void flag(const char *tag, std::optional<bool> value) {
        if (value) {
            this->value(tag, *value ? "1" : "0");
        }
    }
    void extra(const Extra &fields, std::initializer_list<View> reserved) {
        for (auto &text : fields) {
            poll(l);
            limit(text.size() > remaining);
            remaining -= text.size();
            Reader r(text, l);
            r.root();
            if (std::ranges::find(reserved, r.name()) != reserved.end()) {
                throw Invalid("extension shadows field");
            }
            // Re-serialize the parsed element. No preamble or trailing
            // markup supplied by the caller reaches the enclosing document.
            Extra child;
            r.extra(child);
            r.finish();
            auto &s = child.front();
            limit(s.size() > INT_MAX);
            check(xmlTextWriterWriteRawLen(w.get(), BAD_CAST s.data(), int(s.size())));
        }
    }
    void object(const Object &o, Box b) {
        if (o.name.empty()) {
            throw Invalid("name");
        }
        open("object");
        value("name", o.name);
        if (o.pose) {
            value("pose", *o.pose);
        }
        flag("truncated", o.truncated);
        flag("difficult", o.difficult);
        flag("occluded", o.occluded);
        open("bndbox");
        constexpr std::array keys = {"xmin", "ymin", "xmax", "ymax"};
        for (size_t i = 0; i < 4; ++i) {
            value(keys[i], std::to_string(b[i]));
        }
        extra(o.box_extra, {"xmin", "ymin", "xmax", "ymax"});
        close();
        extra(o.extra, {"name", "pose", "bndbox", "truncated", "difficult", "occluded"});
        close();
    }
};
} // namespace
std::string xml(const Document &d, std::span<const Box> boxes, const Limits &l) {
    Writer w(l);
    w.open("annotation");
    w.value("filename", d.file);
    w.open("size");
    w.value("width", std::to_string(d.shape.width));
    w.value("height", std::to_string(d.shape.height));
    if (d.channels) {
        w.value("depth", std::to_string(*d.channels));
    }
    w.extra(d.size_extra, {"width", "height", "depth"});
    w.close();
    w.flag("segmented", d.segmented);
    w.extra(d.extra, {"filename", "size", "segmented", "object"});
    for (size_t i = 0; i < d.objects.size(); ++i) {
        poll(l);
        w.object(d.objects[i], boxes[i]);
    }
    w.close();
    w.check(xmlTextWriterFlush(w.w.get()));
    return {reinterpret_cast<const char *>(xmlBufferContent(w.buffer.get())),
            size_t(xmlBufferLength(w.buffer.get()))};
}
} // namespace didpix::fmt::voc::detail
