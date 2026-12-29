#include "cvat.hpp"
#include <libxml/xmlreader.h>
#include <algorithm>
#include <charconv>
#include <memory>
#include <cmath>

namespace didpix::fmt::cvat {

namespace {

using namespace detail;

View trim(View s) {
    auto start = s.find_first_not_of(" \n\t\r");
    return start == s.npos ? View{} : s.substr(start, s.find_last_not_of(" \n\t\r") - start + 1);
}

View str(const xmlChar *s) {
    return s ? View(reinterpret_cast<const char *>(s)) : View{};
}

template <class T>
T number(View s, View key) {
    s = trim(s);
    if (s.empty()) {
        throw Invalid(std::string(key));
    }
    T v;
    auto r = std::from_chars(s.data(), s.data() + s.size(), v);
    if (r.ec != std::errc{} || r.ptr != s.data() + s.size()) {
        throw Invalid(std::string(key));
    }
    if constexpr (std::is_floating_point_v<T>) {
        if (!std::isfinite(v)) {
            throw Invalid(std::string(key));
        }
    }
    return v;
}

struct FieldsIn {
    Fields values = {};

    std::optional<std::string> take(View key) {
        auto it = std::ranges::find(values, key, [](auto &v) { return View(v.first); });
        if (it == values.end()) {
            return {};
        }
        auto text = std::move(it->second);
        values.erase(it);
        return text;
    }

    std::string get(View key) {
        auto text = take(key);
        if (!text || text->empty()) {
            throw Invalid(std::string(key));
        }
        return std::move(*text);
    }

    template <class T>
    T integer(View key) {
        return number<T>(get(key), key);
    }

    double real(View key) { return integer<double>(key); }

    template <class T>
    std::optional<T> optional(View key) {
        if (auto v = take(key)) {
            return number<T>(*v, key);
        }
        return {};
    }

    std::optional<bool> flag(View key) {
        auto value = optional<unsigned>(key);
        if (!value) {
            return {};
        }
        if (*value > 1) {
            throw Invalid(std::string(key));
        }
        return *value != 0;
    }
};

/// An exception cannot cross the C I/O callback. The owning cursor
/// rethrows the original I/O, cancellation or limit failure synchronously.
struct Input {
    io::Reader reader;
    const Limits &limits;
    std::exception_ptr error = {};
    uint64_t ceiling = UINT64_MAX;
    uint64_t consumed = 0;

    static int copy(void *ptr, char *out, int n) noexcept {
        auto &self = *static_cast<Input *>(ptr);
        if (self.error) {
            return -1;
        }
        try {
            size_t count = std::min(self.limits.chunk, size_t(n));
            auto bytes = std::as_writable_bytes(std::span(out, count));
            auto got = self.reader.read(bytes, self.limits.stop);
            self.consumed += got;
            limit(self.consumed > self.ceiling);
            return int(got);
        } catch (...) {
            self.error = std::current_exception();
            return -1;
        }
    }

    void check() {
        if (error) {
            std::rethrow_exception(error);
        }
    }
};

struct Reader {
    const Limits &limits;
    Input input;
    std::unique_ptr<xmlTextReader, decltype(&xmlFreeTextReader)> cursor{nullptr, xmlFreeTextReader};
    int type = 0;
    size_t records = 0, shapes = 0, points = 0, counts = 0, attributes = 0;

    Reader(io::Reader r, const Limits &bounds) : limits(bounds), input{r, limits} {
        poll(limits);
        limit(r.remaining() > limits.bytes);
        if (!limits.chunk) {
            throw std::invalid_argument("Empty CVAT chunk");
        }
        cursor.reset(xmlReaderForIO(Input::copy, nullptr, &input, nullptr, "UTF-8",
                                    XML_PARSE_NONET | XML_PARSE_NO_XXE | XML_PARSE_NOERROR |
                                        XML_PARSE_NOWARNING | XML_PARSE_BIG_LINES));
        input.check();
        if (!cursor) {
            fail("XML");
        }
        xmlTextReaderSetResourceLoader(
            cursor.get(),
            [](void *, const char *, const char *, xmlResourceType, xmlParserInputFlags,
               xmlParserInput **p) {
                *p = nullptr;
                return XML_IO_LOAD_ERROR;
            },
            nullptr);
    }

    View name() const { return str(xmlTextReaderConstName(cursor.get())); }

    View value() const { return str(xmlTextReaderConstValue(cursor.get())); }

    uint64_t line() const {
        auto p = xmlTextReaderCurrentNode(cursor.get());
        auto n = p ? xmlGetLineNo(p) : xmlTextReaderGetParserLineNumber(cursor.get());
        return uint64_t(std::max(1L, n));
    }

    [[noreturn]] void fail(View key) const {
        throw Invalid(std::string(key), cursor ? line() : 1, records);
    }

    bool advance() {
        poll(limits);
        int status = xmlTextReaderRead(cursor.get());
        input.check();
        if (status < 0) {
            fail("XML syntax");
        }
        if (!status) {
            return false;
        }
        type = xmlTextReaderNodeType(cursor.get());
        limit(size_t(xmlTextReaderDepth(cursor.get())) >= limits.depth);
        if (type == XML_READER_TYPE_DOCUMENT_TYPE || type == XML_READER_TYPE_ENTITY ||
            type == XML_READER_TYPE_ENTITY_REFERENCE ||
            type == XML_READER_TYPE_PROCESSING_INSTRUCTION ||
            xmlTextReaderConstNamespaceUri(cursor.get())) {
            fail("XML node");
        }
        limit(name().size() > limits.text || value().size() > limits.text);
        return true;
    }

    bool next() {
        while (advance()) {
            if (type == XML_READER_TYPE_ELEMENT) {
                return true;
            }
            if (type == XML_READER_TYPE_END_ELEMENT) {
                return false;
            }
            if (type != XML_READER_TYPE_COMMENT && !trim(value()).empty()) {
                fail("mixed XML content");
            }
        }
        return false;
    }

    bool empty() const { return xmlTextReaderIsEmptyElement(cursor.get()) == 1; }

    std::string text() {
        std::string out;
        if (!empty()) {
            while (advance()) {
                if (type == XML_READER_TYPE_END_ELEMENT) {
                    break;
                }
                if (type == XML_READER_TYPE_ELEMENT) {
                    fail("scalar");
                }
                if (type == XML_READER_TYPE_COMMENT) {
                    continue;
                }
                limit(value().size() > limits.text - out.size());
                out += value();
            }
        }
        return out;
    }

    FieldsIn fields() {
        FieldsIn f;
        auto p = cursor.get();
        while (xmlTextReaderMoveToNextAttribute(p) == 1) {
            limit(name().size() > limits.text || value().size() > limits.text ||
                  f.values.size() >= limits.attributes);
            if (xmlTextReaderConstNamespaceUri(p)) {
                fail("namespaced field");
            }
            f.values.emplace_back(name(), value());
        }
        if (!f.values.empty()) {
            xmlTextReaderMoveToElement(p);
        }
        return f;
    }

    void attribute(Fields &attrs) {
        limit(attributes >= limits.attributes);
        ++attributes;
        auto f = fields();
        auto key = f.get("name");
        if (!f.values.empty()) {
            fail("attribute");
        }
        attrs.emplace_back(std::move(key), text());
    }

    Header metadata() {
        if (!next() || name() != "annotations" || empty() || !fields().values.empty()) {
            fail("annotations");
        }
        if (!next() || name() != "version" || trim(text()) != "1.1") {
            fail("version");
        }
        if (!next() || name() != "meta") {
            fail("meta");
        }
        input.ceiling =
            input.consumed + std::min<uint64_t>(limits.metadata, UINT64_MAX - input.consumed);
        std::unique_ptr<xmlChar, xmlFreeFunc> xml(xmlTextReaderReadOuterXml(cursor.get()), xmlFree);
        input.check();
        input.ceiling = UINT64_MAX;
        if (!xml) {
            fail("meta");
        }
        auto h = header(str(xml.get()), Mode::image, limits);
        if (!empty()) {
            int level = 1;
            while (level && advance()) {
                if (type == XML_READER_TYPE_ELEMENT && !empty()) {
                    ++level;
                }
                if (type == XML_READER_TYPE_END_ELEMENT) {
                    --level;
                }
            }
            if (level) {
                fail("meta");
            }
        }
        return h;
    }

    Points coordinates(View s) {
        Points out;
        while (true) {
            auto end = s.find(';');
            auto item = s.substr(0, end);
            auto comma = item.find(',');
            if (comma == item.npos) {
                fail("points");
            }
            limit(points >= limits.points);
            if (!(points++ % 2048)) {
                poll(limits);
            }
            out.push_back({number<double>(item.substr(0, comma), "x"),
                           number<double>(item.substr(comma + 1), "y")});
            if (end == s.npos) {
                return out;
            }
            s.remove_prefix(end + 1);
        }
    }

    Mask mask_data(FieldsIn &f) {
        auto x = f.integer<uint32_t>("left"), y = f.integer<uint32_t>("top");
        auto w = f.integer<uint32_t>("width"), h = f.integer<uint32_t>("height");
        if (!w || !h || w > UINT32_MAX - x || h > UINT32_MAX - y) {
            fail("mask extent");
        }
        Mask m{mask::rect(x, y, x + w, y + h), {}};
        auto raw = f.get("rle");
        View s = raw;
        while (true) {
            auto end = s.find(',');
            limit(counts >= limits.counts);
            if (!(counts++ % 2048)) {
                poll(limits);
            }
            m.counts.push_back(number<uint64_t>(s.substr(0, end), "rle"));
            if (end == s.npos) {
                return m;
            }
            s.remove_prefix(end + 1);
        }
    }

    Shape shape(bool nested = false) {
        limit(shapes >= limits.shapes);
        ++shapes;
        auto i = std::ranges::find(kinds, name());
        if (i == kinds.end() || (nested && name() != "points")) {
            fail(name());
        }
        auto f = fields();
        Shape s{Kind(i - kinds.begin()), f.take("label").value_or("")};
        s.frame = f.optional<Id>("frame");
        s.group = f.optional<Id>("group_id");
        s.source = f.take("source");
        s.outside = f.flag("outside");
        s.occluded = f.flag("occluded");
        s.keyframe = f.flag("keyframe");
        s.z = f.optional<int64_t>("z_order");
        s.rotation = f.optional<double>("rotation");
        switch (s.kind) {
        case Kind::box:
            s.geometry = geo::XYXY{f.real("xtl"), f.real("ytl"), f.real("xbr"), f.real("ybr")};
            break;
        case Kind::ellipse:
            s.geometry = Ellipse{{f.real("cx"), f.real("cy")}, {f.real("rx"), f.real("ry")}};
            break;
        case Kind::polygon:
        case Kind::polyline:
        case Kind::points:
            s.geometry = coordinates(f.get("points"));
            break;
        case Kind::mask:
            s.geometry = mask_data(f);
            break;
        default:
            break;
        }
        s.extra = std::move(f.values);
        if (!empty()) {
            while (next()) {
                if (name() == "attribute") {
                    attribute(s.attributes);
                } else if (s.kind == Kind::skeleton) {
                    s.elements.push_back(shape(true));
                } else {
                    fail("shape child");
                }
            }
        }
        return s;
    }

    Record item() {
        limit(records >= limits.records);
        auto f = fields();
        auto id = f.integer<Id>("id");
        if (name() == "image") {
            Image img{
                id, f.get("name"), {f.integer<uint32_t>("width"), f.integer<uint32_t>("height")}};
            img.extra = std::move(f.values);
            if (!empty()) {
                while (next()) {
                    img.shapes.push_back(shape());
                }
            }
            return img;
        }
        if (name() != "track") {
            fail("record type");
        }
        Track t{id, f.get("label"), {}};
        t.source = f.take("source");
        t.group = f.optional<Id>("group_id");
        t.extra = std::move(f.values);
        if (!empty()) {
            while (next()) {
                if (name() == "attribute") {
                    attribute(t.attributes);
                } else {
                    t.keys.push_back(shape());
                }
            }
        }
        return t;
    }
};

} // namespace

Report scan(io::Reader input, const Receive &receive, const Limits &limits) {
    Reader r(input, limits);
    Report report{r.metadata()};
    Validator validate(report, limits);
    while (r.next()) {
        auto line = r.line();
        Record row;
        try {
            row = r.item();
            validate.record(row);
        } catch (const Invalid &e) {
            if (e.line) {
                throw;
            }
            throw Invalid(e.field, line, r.records);
        } catch (const std::invalid_argument &e) {
            throw Invalid(e.what(), line, r.records);
        }
        poll(limits);
        if (receive) {
            receive(report.header, std::move(row));
        }
        ++r.records;
    }
    if (r.type != XML_READER_TYPE_END_ELEMENT || r.name() != "annotations" || r.next()) {
        r.fail("annotations end");
    }
    poll(limits);
    return report;
}

Document read(io::Reader input, const Limits &limits) {
    std::vector<Record> rows;
    auto report =
        scan(input, [&](const Header &, Record &&row) { rows.push_back(std::move(row)); }, limits);
    return {std::move(report.header), std::move(rows)};
}

std::vector<Evidence> probe(io::Reader input, ResourceKey source, const Limits &limits) {
    std::optional<Mode> mode;
    bool bad = false;
    try {
        auto bounded = input.window({input.tell(), std::min(input.remaining(), limits.bytes)});
        Reader r(bounded, limits);
        mode = r.metadata().mode;
    } catch (const Invalid &) {
        bad = input.remaining() <= limits.bytes;
    }
    std::vector<Evidence> out;
    for (auto candidate : {Mode::image, Mode::video}) {
        auto s = bad || (mode && *mode != candidate) ? Signal::contradicts
                 : mode                              ? Signal::structure
                                                     : Signal::missing;
        out.push_back({profile(candidate).key, s, source.id, 0, "CVAT 1.1 task mode"});
    }
    return out;
}

} // namespace didpix::fmt::cvat
