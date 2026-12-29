#include "yolo.hpp"
#include <yaml.h>
#include <charconv>
#include <set>
#include <map>
#include <algorithm>

namespace didpix::fmt::yolo {

Invalid::Invalid(std::string s, size_t row, size_t col)
    : std::invalid_argument(std::move(s)), line(row), column(col) {}

namespace {

using namespace detail;

void scalar(std::string_view s, const Limits &limits) {
    limit(s.size() > limits.scalar);
    if (s.empty() || std::ranges::any_of(s, [](unsigned char c) { return c < 32 || c == 127; })) {
        throw std::invalid_argument("Invalid empty or control scalar");
    }
}

void vocabulary(std::span<const std::string> names, const Limits &limits) {
    limit(names.size() > limits.entries);
    std::set<std::string_view> unique;
    for (auto &name : names) {
        poll(limits.stop);
        scalar(name, limits);
        if (!unique.insert(name).second) {
            throw std::invalid_argument("Duplicate class name");
        }
    }
}

/// A manifest is a small, separately capped resource. Refuse expansion
/// before constructing a tree and accept only the fixed event grammar.
struct Parser {
    const Limits &limits;
    yaml_parser_t parser{};
    yaml_event_t event{};

    explicit Parser(const Limits &bounds) : limits(bounds) {
        if (!yaml_parser_initialize(&parser)) {
            throw std::bad_alloc();
        }
    }

    Parser(const Parser &) = delete;

    ~Parser() {
        yaml_event_delete(&event);
        yaml_parser_delete(&parser);
    }

    [[noreturn]] void fail(const char *message) const {
        throw Invalid(message, event.start_mark.line + 1, event.start_mark.column + 1);
    }

    void next() {
        poll(limits.stop);
        yaml_event_delete(&event);
        if (!yaml_parser_parse(&parser, &event)) {
            throw Invalid("Invalid YAML", parser.problem_mark.line + 1,
                          parser.problem_mark.column + 1);
        }
        auto &d = event.data;
        if (event.type == YAML_ALIAS_EVENT ||
            (event.type == YAML_MAPPING_START_EVENT &&
             (d.mapping_start.anchor || d.mapping_start.tag)) ||
            (event.type == YAML_SEQUENCE_START_EVENT &&
             (d.sequence_start.anchor || d.sequence_start.tag)) ||
            (event.type == YAML_SCALAR_EVENT && (d.scalar.anchor || d.scalar.tag))) {
            fail("Aliases, anchors and tags are not supported");
        }
    }

    void take(yaml_event_type_t t) {
        if (event.type != t) {
            fail("Unexpected YAML structure");
        }
        next();
    }

    std::string_view value() {
        if (event.type != YAML_SCALAR_EVENT) {
            fail("Expected YAML scalar");
        }
        auto &s = event.data.scalar;
        std::string_view v(reinterpret_cast<const char *>(s.value), s.length);
        try {
            scalar(v, limits);
        } catch (const std::invalid_argument &) {
            fail("Invalid scalar");
        }
        return v;
    }

    std::string text() {
        std::string out(value());
        next();
        return out;
    }

    size_t number() {
        auto s = value();
        size_t n;
        auto r = std::from_chars(s.data(), s.data() + s.size(), n);
        if (r.ec != std::errc{} || r.ptr != s.data() + s.size()) {
            fail("Expected unsigned integer");
        }
        next();
        return n;
    }

    template <class T, class F>
    void list(std::vector<T> &out, F read) {
        take(YAML_SEQUENCE_START_EVENT);
        while (event.type != YAML_SEQUENCE_END_EVENT) {
            limit(out.size() >= limits.entries);
            out.push_back((this->*read)());
        }
        next();
        if (out.empty()) {
            fail("Empty YAML sequence");
        }
    }

    void names(Manifest &m) {
        if (event.type == YAML_SEQUENCE_START_EVENT) {
            return list(m.names, &Parser::text);
        }
        take(YAML_MAPPING_START_EVENT);
        std::map<size_t, std::string> ordered;
        while (event.type != YAML_MAPPING_END_EVENT) {
            limit(ordered.size() >= limits.entries);
            auto i = number();
            if (!ordered.emplace(i, text()).second) {
                fail("Duplicate class index");
            }
        }
        if (ordered.empty()) {
            fail("Empty names");
        }
        for (auto &[i, v] : ordered) {
            if (i != m.names.size()) {
                fail("Noncontiguous class indices");
            }
            m.names.push_back(std::move(v));
        }
        next();
    }

    Manifest parse(std::span<const std::byte> bytes) {
        yaml_parser_set_input_string(&parser, reinterpret_cast<const unsigned char *>(bytes.data()),
                                     bytes.size());
        yaml_parser_set_encoding(&parser, YAML_UTF8_ENCODING);
        next();
        take(YAML_STREAM_START_EVENT);
        take(YAML_DOCUMENT_START_EVENT);
        take(YAML_MAPPING_START_EVENT);
        Manifest m;
        std::set<std::string> seen;
        std::vector<size_t> flip;
        while (event.type != YAML_MAPPING_END_EVENT) {
            std::string k(value());
            if (!seen.insert(k).second) {
                fail("Duplicate manifest key");
            }
            if (k != "path" && k != "names" && k != "nc" && k != "kpt_shape" && k != "flip_idx" &&
                k != "train" && k != "val" && k != "test") {
                fail("Unsupported manifest key");
            }
            next();
            if (k == "path") {
                m.root = text();
            } else if (k == "names") {
                names(m);
            } else if (k == "nc") {
                m.count = number();
            } else if (k == "kpt_shape") {
                take(YAML_SEQUENCE_START_EVENT);
                auto n = number(), d = number();
                if (d != 2 && d != 3) {
                    fail("Pose width must be two or three");
                }
                m.pose = Pose{n, static_cast<unsigned>(d)};
                take(YAML_SEQUENCE_END_EVENT);
            } else if (k == "flip_idx") {
                list(flip, &Parser::number);
            } else {
                auto &v = k == "train" ? m.train : k == "test" ? m.test : m.val;
                if (event.type == YAML_SCALAR_EVENT) {
                    v.push_back(text());
                } else {
                    list(v, &Parser::text);
                }
            }
        }
        take(YAML_MAPPING_END_EVENT);
        take(YAML_DOCUMENT_END_EVENT);
        if (event.type != YAML_STREAM_END_EVENT) {
            fail("Multiple YAML documents");
        }
        if (!seen.contains("nc")) {
            m.count = m.names.size();
        }
        if (m.pose) {
            m.pose->flip = std::move(flip);
        } else if (!flip.empty()) {
            fail("Missing kpt_shape");
        }
        try {
            validate(m, limits);
        } catch (const std::invalid_argument &e) {
            fail(e.what());
        }
        return m;
    }
};

std::vector<std::string> lines(io::Reader input, bool files, const Limits &limits) {
    poll(limits.stop);
    auto bytes = input.take(input.remaining(), limits.bytes, limits.stop);
    std::vector<std::string> result;
    if (bytes.empty()) {
        return result;
    }
    std::string_view v(reinterpret_cast<const char *>(bytes.data()), bytes.size());
    if (v.starts_with("\xef\xbb\xbf")) {
        v.remove_prefix(3);
    }
    while (!v.empty()) {
        poll(limits.stop);
        auto n = v.find('\n');
        auto part = v.substr(0, n);
        if (part.ends_with('\r')) {
            part.remove_suffix(1);
        }
        limit(result.size() >= limits.entries);
        scalar(part, limits);
        if (files) {
            (void)path(part);
        }
        result.emplace_back(part);
        if (n == v.npos) {
            break;
        }
        v.remove_prefix(n + 1);
    }
    if (!files) {
        vocabulary(result, limits);
    }
    return result;
}

struct Writer {
    const Limits &limits;
    std::string out = {};

    void add(std::string_view s) {
        limit(s.size() > limits.bytes - out.size());
        out += s;
    }

    void quote(std::string_view s) {
        add("'");
        while (true) {
            auto i = s.find('\'');
            add(s.substr(0, i));
            if (i == s.npos) {
                break;
            }
            add("''");
            s.remove_prefix(i + 1);
        }
        add("'");
    }

    void strings(std::string_view key, std::span<const std::string> values) {
        if (values.empty()) {
            return;
        }
        add(key);
        for (auto &v : values) {
            poll(limits.stop);
            add("\n  - ");
            quote(v);
        }
        add("\n");
    }
};

std::string emit(std::span<const std::string> values, bool files, const Limits &limits) {
    poll(limits.stop);
    limit(values.size() > limits.entries);
    if (!files) {
        vocabulary(values, limits);
    }
    Writer w{limits};
    for (auto &s : values) {
        poll(limits.stop);
        scalar(s, limits);
        if (files) {
            (void)path(s);
        }
        w.add(s);
        w.add("\n");
    }
    return std::move(w.out);
}

} // namespace

namespace detail {
std::string path(std::string_view name) {
    if (name.starts_with("./")) {
        name.remove_prefix(2);
    }
    if (name.ends_with('/')) {
        name.remove_suffix(1);
    }
    return relative_path(name);
}

void validate(const Manifest &manifest, const Limits &limits) {
    poll(limits.stop);
    limit(manifest.count > limits.entries);
    if (!manifest.count || (!manifest.names.empty() && manifest.names.size() != manifest.count)) {
        throw std::invalid_argument("Incorrect vocabulary size");
    }
    vocabulary(manifest.names, limits);
    if (!manifest.root.empty()) {
        scalar(manifest.root, limits);
        if (manifest.root != "." && manifest.root != "./") {
            (void)path(manifest.root);
        }
    }
    for (auto v : {&manifest.train, &manifest.val, &manifest.test}) {
        limit(v->size() > limits.entries);
        for (auto &s : *v) {
            poll(limits.stop);
            scalar(s, limits);
            (void)path(s);
        }
    }
    if (manifest.pose) {
        auto &p = *manifest.pose;
        limit(p.joints > limits.entries);
        if (!p.joints || (p.dimensions != 2 && p.dimensions != 3) ||
            (!p.flip.empty() && p.flip.size() != p.joints)) {
            throw std::invalid_argument("Invalid pose shape");
        }
        for (size_t i = 0; i < p.flip.size(); ++i) {
            if (p.flip[i] >= p.joints || p.flip[p.flip[i]] != i) {
                throw std::invalid_argument("Flip must be an involution");
            }
        }
    }
}

} // namespace detail

Manifest read(io::Reader input, const Limits &limits) {
    detail::poll(limits.stop);
    if (!input.remaining()) {
        throw Invalid("Empty manifest", 1, 1);
    }
    auto bytes = input.take(input.remaining(), limits.bytes, limits.stop);
    return Parser(limits).parse(bytes);
}

std::string write(const Manifest &manifest, const Limits &limits) {
    detail::validate(manifest, limits);
    Writer w{limits};
    if (!manifest.root.empty()) {
        w.add("path: ");
        w.quote(manifest.root);
        w.add("\n");
    }
    w.strings("train:", manifest.train);
    w.strings("val:", manifest.val);
    w.strings("test:", manifest.test);
    w.add("nc: ");
    w.add(std::to_string(manifest.count));
    w.add("\n");
    w.strings("names:", manifest.names);
    if (manifest.pose) {
        auto &p = *manifest.pose;
        w.add("kpt_shape: [");
        w.add(std::to_string(p.joints));
        w.add(", ");
        w.add(std::to_string(p.dimensions));
        w.add("]\n");
        if (!p.flip.empty()) {
            w.add("flip_idx: [");
            for (size_t i = 0; i < p.flip.size(); ++i) {
                if (i) {
                    w.add(", ");
                }
                w.add(std::to_string(p.flip[i]));
            }
            w.add("]\n");
        }
    }
    return std::move(w.out);
}

std::vector<std::string> classes(io::Reader reader, const Limits &limits) {
    return lines(reader, false, limits);
}

std::vector<std::string> paths(io::Reader reader, const Limits &limits) {
    return lines(reader, true, limits);
}

std::string classes(std::span<const std::string> v, const Limits &limits) {
    return emit(v, false, limits);
}

std::string paths(std::span<const std::string> v, const Limits &limits) {
    return emit(v, true, limits);
}

} // namespace didpix::fmt::yolo
