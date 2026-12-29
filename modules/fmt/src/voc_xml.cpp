#include "voc_reader.hpp"

namespace didpix::fmt::voc {

namespace {

using namespace detail;

// Track singleton children within the current XML element. Repetition is valid only for
// explicitly repeatable fields.
struct Seen {
    Reader &reader;
    std::set<std::string, std::less<>> names = {};

    void once(const std::string &k) {
        if (!names.insert(k).second) {
            reader.fail(k);
        }
    }

    void require(std::initializer_list<View> keys) const {
        for (auto k : keys) {
            if (!names.contains(k)) {
                reader.fail(k);
            }
        }
    }
};

void size(Reader &reader, Document &document) {
    Seen fields{reader};
    reader.children([&](const std::string &key) {
        if (key == "width" || key == "height" || key == "depth") {
            fields.once(key);
            auto n = reader.integer<uint32_t>(key);
            if (!n) {
                reader.fail(key);
            }
            if (key == "width") {
                document.shape.width = n;
            }
            if (key == "height") {
                document.shape.height = n;
            }
            if (key == "depth") {
                document.channels = n;
            }
        } else {
            reader.extra(document.size_extra);
        }
    });
    fields.require({"width", "height"});
}

void box(Reader &reader, Object &object, Convention c) {
    Seen fields{reader};
    constexpr std::array<View, 4> names = {"xmin", "ymin", "xmax", "ymax"};
    Box b{};
    reader.children([&](const std::string &key) {
        auto i = std::ranges::find(names, key);
        if (i == names.end()) {
            reader.extra(object.box_extra);
            return;
        }
        fields.once(key);
        b[size_t(i - names.begin())] = reader.integer<int64_t>(key);
    });
    fields.require({"xmin", "xmax", "ymin", "ymax"});
    try {
        object.box = pixels(b, c);
    } catch (const Invalid &) {
        reader.fail("bndbox");
    }
}

Object object(Reader &reader, Convention c) {
    Object o{};
    Seen fields{reader};
    reader.children([&](const std::string &key) {
        if (key == "name" || key == "pose" || key == "bndbox" || key == "difficult" ||
            key == "truncated" || key == "occluded") {
            fields.once(key);
        } else {
            reader.extra(o.extra);
            return;
        }
        if (key == "name") {
            o.name = reader.text();
        } else if (key == "pose") {
            o.pose = reader.text();
        } else if (key == "bndbox") {
            box(reader, o, c);
        } else if (key == "difficult") {
            o.difficult = reader.flag(key);
        } else if (key == "truncated") {
            o.truncated = reader.flag(key);
        } else {
            o.occluded = reader.flag(key);
        }
    });
    fields.require({"name", "bndbox"});
    if (o.name.empty()) {
        reader.fail("name");
    }
    return o;
}

std::vector<std::byte> bytes(io::Reader input, const Limits &limits) {
    limit(input.remaining() > limits.bytes || input.remaining() > INT_MAX);
    return input.take(input.remaining(), limits.bytes, limits.stop);
}

View view(std::span<const std::byte> v) {
    if (v.empty()) {
        throw Invalid("empty XML");
    }
    return {reinterpret_cast<const char *>(v.data()), v.size()};
}

} // namespace

Document read(io::Reader input, Dialect d, const Limits &limits) {
    (void)profile(d);
    if (d.task != Task::detection) {
        throw std::invalid_argument("VOC XML requires a detection profile");
    }
    auto data = bytes(input, limits);
    Reader r(view(data), limits);
    r.root();
    if (r.name() != "annotation") {
        r.fail("annotation");
    }
    Seen fields{r};
    Document doc{};
    r.children([&](const std::string &key) {
        if (key == "object") {
            limit(doc.objects.size() >= limits.rows);
            doc.objects.push_back(object(r, d.coordinates));
        } else if (key == "filename" || key == "size" || key == "segmented") {
            fields.once(key);
            if (key == "filename") {
                doc.file = r.text();
                try {
                    (void)relative_path(doc.file);
                } catch (const std::invalid_argument &) {
                    r.fail(key);
                }
            } else if (key == "size") {
                size(r, doc);
            } else {
                doc.segmented = r.flag(key);
            }
        } else {
            r.extra(doc.extra);
        }
    });
    fields.require({"filename", "size"});
    r.finish();
    return doc;
}

std::vector<Evidence> probe(io::Reader input, ResourceKey source, const Limits &limits) {
    Signal signal = Signal::missing;
    if (input.remaining() && input.remaining() <= limits.bytes) {
        try {
            auto data = bytes(input, limits);
            Reader r(view(data), limits);
            r.root();
            if (r.name() != "annotation") {
                signal = Signal::contradicts;
            } else {
                bool filename = false, dimensions = false;
                r.children([&](const std::string &k) {
                    filename |= k == "filename";
                    dimensions |= k == "size";
                    r.skip();
                });
                r.finish();
                if (filename && dimensions) {
                    signal = Signal::structure;
                }
            }
        } catch (const Invalid &) {
            signal = Signal::contradicts;
        }
    }
    std::vector<Evidence> out;
    for (auto y : {Year::voc2007, Year::voc2012}) {
        for (auto c :
             {Convention::one_inclusive, Convention::zero_inclusive, Convention::zero_half_open}) {
            out.push_back({profile({y, Task::detection, c}).key, signal, source.id, 0,
                           "XML does not identify a year or coordinate origin"});
        }
    }
    return out;
}

} // namespace didpix::fmt::voc
