#include "cvat.hpp"
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <algorithm>
#include <charconv>
#include <memory>

namespace didpix::fmt::cvat {

namespace {

using namespace detail;
using Node = xmlNode *;

View name(Node n) {
    return reinterpret_cast<const char *>(n->name);
}

Node child(Node n, View key) {
    Node out = nullptr;
    for (Node p = xmlFirstElementChild(n); p; p = xmlNextElementSibling(p)) {
        if (name(p) != key) {
            continue;
        }
        if (out) {
            throw Invalid("duplicate " + std::string(key));
        }
        out = p;
    }
    return out;
}

std::string content(Node n, const Limits &limits) {
    if (!n || xmlFirstElementChild(n)) {
        throw Invalid("metadata field");
    }
    std::unique_ptr<xmlChar, xmlFreeFunc> text(xmlNodeGetContent(n), xmlFree);
    if (!text) {
        throw Invalid("metadata value");
    }
    View s(reinterpret_cast<const char *>(text.get()));
    limit(s.size() > limits.text);
    auto first = s.find_first_not_of(" \n\t\r");
    return first == s.npos
               ? std::string{}
               : std::string(s.substr(first, s.find_last_not_of(" \n\t\r") - first + 1));
}

template <class T>
T integer(Node n, const Limits &limits) {
    auto s = content(n, limits);
    T v;
    auto r = std::from_chars(s.data(), s.data() + s.size(), v);
    if (r.ec != std::errc{} || r.ptr != s.data() + s.size()) {
        throw Invalid("metadata integer");
    }
    return v;
}

void inspect(Node n, size_t depth, const Limits &limits) {
    if (n->ns || n->nsDef) {
        throw Invalid("metadata namespace");
    }
    poll(limits);
    limit(depth > limits.depth);
    for (auto p = n->children; p; p = p->next) {
        if (p->type == XML_ELEMENT_NODE) {
            inspect(p, depth + 1, limits);
        } else if (p->type != XML_TEXT_NODE && p->type != XML_CDATA_SECTION_NODE &&
                   p->type != XML_COMMENT_NODE) {
            throw Invalid("metadata node");
        }
    }
}

// Metadata is self-contained. Disallow external resources before the XML
// parser can resolve a reference supplied by the input.
using XmlDocument = std::unique_ptr<xmlDoc, decltype(&xmlFreeDoc)>;

XmlDocument parse_metadata(std::string_view xml, const Limits &limits) {
    poll(limits);
    limit(xml.size() > limits.metadata || xml.size() > INT_MAX);
    if (xml.empty() || xml.find('\0') != xml.npos || xml.find("<!DOCTYPE") != xml.npos) {
        throw Invalid("meta");
    }
    using Context = std::unique_ptr<xmlParserCtxt, decltype(&xmlFreeParserCtxt)>;
    Context ctxt(xmlNewParserCtxt(), xmlFreeParserCtxt);
    if (!ctxt) {
        throw std::bad_alloc();
    }
    xmlCtxtSetResourceLoader(
        ctxt.get(),
        [](void *, const char *, const char *, xmlResourceType, xmlParserInputFlags,
           xmlParserInput **p) {
            *p = nullptr;
            return XML_IO_LOAD_ERROR;
        },
        nullptr);
    XmlDocument doc(xmlCtxtReadMemory(ctxt.get(), xml.data(), int(xml.size()), nullptr, "UTF-8",
                                      XML_PARSE_NONET | XML_PARSE_NO_XXE | XML_PARSE_NOERROR |
                                          XML_PARSE_NOWARNING),
                    xmlFreeDoc);
    if (!doc || doc->intSubset || doc->extSubset) {
        throw Invalid("meta");
    }
    return doc;
}

void read_rules(Node labels, Header &result, const Limits &limits) {
    std::set<std::pair<std::string, std::string>> seen;
    for (auto label = xmlFirstElementChild(labels); label; label = xmlNextElementSibling(label)) {
        if (name(label) != "label") {
            continue;
        }
        auto key = content(child(label, "name"), limits);
        auto attributes = child(label, "attributes");
        if (!attributes) {
            continue;
        }
        for (auto attribute = xmlFirstElementChild(attributes); attribute;
             attribute = xmlNextElementSibling(attribute)) {
            if (name(attribute) != "attribute") {
                continue;
            }
            auto field = content(child(attribute, "name"), limits);
            auto mutability = content(child(attribute, "mutable"), limits);
            if (mutability != "true" && mutability != "false" && mutability != "0" &&
                mutability != "1" && mutability != "True" && mutability != "False") {
                throw Invalid("mutable");
            }
            if (!seen.emplace(key, field).second) {
                throw Invalid("duplicate attribute rule");
            }
            limit(result.rules.size() >= limits.attributes);
            result.rules.push_back(
                {key, std::move(field),
                 mutability == "1" || mutability == "true" || mutability == "True"});
        }
    }
}

} // namespace

Header header(std::string_view xml, Mode fallback, const Limits &limits) {
    const auto doc = parse_metadata(xml, limits);
    auto root = xmlDocGetRootElement(doc.get());
    if (!root || name(root) != "meta" || root->ns) {
        throw Invalid("meta");
    }
    inspect(root, 1, limits);
    auto task = child(root, "task");
    auto project = child(root, "project");
    if ((!task) == (!project)) {
        throw Invalid("task or project");
    }
    if (!task) {
        task = project;
    }
    Header result{fallback, {}};
    if (auto id = child(task, "id")) {
        result.task = integer<Id>(id, limits);
    }
    if (auto node = child(task, "mode")) {
        auto mode = content(node, limits);
        if (mode == "annotation") {
            result.mode = Mode::image;
        } else if (mode == "interpolation") {
            result.mode = Mode::video;
        } else {
            throw Invalid("mode");
        }
    }
    if (auto size = child(task, "original_size")) {
        result.original = mask::Shape{integer<uint32_t>(child(size, "width"), limits),
                                      integer<uint32_t>(child(size, "height"), limits)};
        frame(*result.original);
    }
    if (auto labels = child(task, "labels")) {
        read_rules(labels, result, limits);
    }

    // Serialize only the validated meta element. A prologue, external subset
    // or trailing markup must never be embedded into the destination.
    std::unique_ptr<xmlBuffer, decltype(&xmlBufferFree)> buffer(xmlBufferCreate(), xmlBufferFree);
    if (!buffer) {
        throw std::bad_alloc();
    }
    int n = xmlNodeDump(buffer.get(), doc.get(), root, 0, 0);
    if (n < 0) {
        throw Invalid("meta serialization");
    }
    limit(size_t(n) > limits.metadata);
    result.metadata.assign(reinterpret_cast<const char *>(xmlBufferContent(buffer.get())),
                           size_t(n));
    return result;
}

} // namespace didpix::fmt::cvat
