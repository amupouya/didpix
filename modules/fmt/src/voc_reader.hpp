#pragma once

#include "voc.hpp"
#include <libxml/xmlreader.h>
#include <memory>
#include <algorithm>
#include <charconv>
#include <set>
#if LIBXML_VERSION < 21400
#error "DidPix VOC requires libxml2 >= 2.14 with per-reader resource isolation"
#endif
namespace didpix::fmt::voc::detail {

using View = std::string_view;

inline View string(const xmlChar *s) {
    return s ? View(reinterpret_cast<const char *>(s)) : View{};
}

inline View trim(View s) {
    auto start = s.find_first_not_of(" \n\r\t");
    if (start == s.npos) {
        return {};
    }
    return s.substr(start, s.find_last_not_of(" \n\r\t") - start + 1);
}

/// Only a single, byte-capped UTF-8 document is accepted. Resource loading
/// is denied per parser, without changing libxml's process-wide defaults.
class Reader {
public:
    Reader(View bytes, const Limits &bounds)
        : limits(bounds), source(bytes), budget(limits.extensions) {
        poll(limits);
        limit(bytes.size() > limits.bytes || bytes.size() > INT_MAX);
        if (bytes.empty() || bytes.find('\0') != bytes.npos ||
            bytes.find("<!DOCTYPE") != bytes.npos) {
            throw Invalid("XML input");
        }
        parser.reset(xmlReaderForMemory(bytes.data(), int(bytes.size()), nullptr, "UTF-8",
                                        XML_PARSE_NONET | XML_PARSE_NO_XXE | XML_PARSE_NOERROR |
                                            XML_PARSE_NOWARNING | XML_PARSE_BIG_LINES));
        if (!parser) {
            throw Invalid("XML reader");
        }
        xmlTextReaderSetResourceLoader(
            parser.get(),
            [](void *, const char *, const char *, xmlResourceType, xmlParserInputFlags,
               xmlParserInput **result) {
                *result = nullptr;
                return XML_IO_LOAD_ERROR;
            },
            nullptr);
    }

    [[noreturn]] void fail(View field) const {
        auto node = xmlTextReaderCurrentNode(parser.get());
        long number = node ? xmlGetLineNo(node) : xmlTextReaderGetParserLineNumber(parser.get());
        size_t pos = 0;
        for (long i = 1; i < number; ++i) {
            auto n = source.find('\n', pos);
            if (n == source.npos) {
                break;
            }
            pos = n + 1;
        }
        throw Invalid(std::string(field), uint64_t(std::max(1L, number)), pos);
    }

    bool advance() {
        poll(limits);
        auto p = parser.get();
        int status = xmlTextReaderRead(p);
        if (status < 0) {
            fail("XML syntax");
        }
        if (!status) {
            return false;
        }
        int depth = xmlTextReaderDepth(p);
        limit(depth < 0 || size_t(depth) >= limits.depth);
        type = xmlTextReaderNodeType(p);
        if (type == XML_READER_TYPE_DOCUMENT_TYPE || type == XML_READER_TYPE_ENTITY_REFERENCE ||
            type == XML_READER_TYPE_ENTITY || type == XML_READER_TYPE_PROCESSING_INSTRUCTION) {
            fail("XML node");
        }
        limit(name().size() > limits.text || value().size() > limits.text);
        return true;
    }

    View name() const { return string(xmlTextReaderConstName(parser.get())); }

    View value() const { return string(xmlTextReaderConstValue(parser.get())); }

    bool start() const { return type == XML_READER_TYPE_ELEMENT; }

    bool end() const { return type == XML_READER_TYPE_END_ELEMENT; }

    bool empty() const { return xmlTextReaderIsEmptyElement(parser.get()) == 1; }

    void plain() const {
        if (xmlTextReaderHasAttributes(parser.get()) == 1 ||
            xmlTextReaderConstNamespaceUri(parser.get())) {
            fail(name());
        }
    }

    bool whitespace() const {
        return type == XML_READER_TYPE_COMMENT || type == XML_READER_TYPE_WHITESPACE ||
               type == XML_READER_TYPE_SIGNIFICANT_WHITESPACE ||
               (type == XML_READER_TYPE_TEXT && trim(value()).empty());
    }

    void root() {
        while (advance()) {
            if (start()) {
                return;
            }
            if (!whitespace()) {
                fail("root");
            }
        }
        fail("missing root");
    }

    template <class Accept>
    void children(Accept accept) {
        plain();
        if (empty()) {
            return;
        }
        while (advance()) {
            if (end()) {
                return;
            }
            if (start()) {
                std::string tag(name());
                accept(tag);
            } else if (!whitespace()) {
                fail("mixed XML content");
            }
        }
        fail("unclosed element");
    }

    std::string text() {
        plain();
        std::string out;
        if (!empty()) {
            while (advance()) {
                if (end()) {
                    break;
                }
                if (start()) {
                    fail("expected scalar");
                }
                if (type == XML_READER_TYPE_COMMENT) {
                    continue;
                }
                auto part = value();
                limit(part.size() > limits.text - out.size());
                out += part;
            }
        }
        return std::string(trim(out));
    }

    template <class T>
    T integer(View field) {
        auto s = text();
        T n;
        auto r = std::from_chars(s.data(), s.data() + s.size(), n);
        if (r.ec != std::errc{} || r.ptr != s.data() + s.size()) {
            fail(field);
        }
        return n;
    }

    bool flag(View field) {
        auto n = integer<unsigned>(field);
        if (n > 1) {
            fail(field);
        }
        return n != 0;
    }

    void skip() {
        if (empty()) {
            return;
        }
        int level = 1;
        while (level && advance()) {
            if (start() && !empty()) {
                ++level;
            }
            if (end()) {
                --level;
            }
        }
        if (level) {
            fail("truncated extension");
        }
    }

    void extra(Extra &output) {
        std::unique_ptr<xmlChar, xmlFreeFunc> raw(xmlTextReaderReadOuterXml(parser.get()), xmlFree);
        if (!raw) {
            fail("extension");
        }
        auto s = string(raw.get());
        limit(s.size() > budget);
        budget -= s.size();
        output.emplace_back(s);
        skip();
    }

    void finish() {
        while (advance()) {
            if (!whitespace()) {
                fail("trailing XML");
            }
        }
    }

    const Limits &limits;

private:
    View source;
    size_t budget;
    std::unique_ptr<xmlTextReader, decltype(&xmlFreeTextReader)> parser{nullptr, xmlFreeTextReader};
    int type = 0;
};

} // namespace didpix::fmt::voc::detail
