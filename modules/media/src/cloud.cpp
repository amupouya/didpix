#include "cloud.hpp"
#include <didpix/tensor/cast.hpp>
#include <algorithm>
#include <bit>
#include <charconv>
#include <cstring>
#include <map>
#include <iterator>
#include <cctype>
#include <numeric>
#include <sstream>
#include <set>

namespace didpix::media {

namespace cloud {
namespace {

// Buffer line-oriented formats and let LASzip perform bounded random reads
// against the same handle. tellg refers to unread bytes, not the next refill.
class Buffer : public std::streambuf {
    io::Reader reader;
    const Limits &limits;
    std::array<char, 32768> block;

public:
    Buffer(io::Reader r, const Limits &bounds)
        : reader(r.window({r.tell(), r.remaining()})), limits(bounds) {}

    int_type underflow() override {
        auto n = reader.read(std::as_writable_bytes(std::span(block)), limits.stop);
        setg(block.data(), block.data(), block.data() + n);
        return n ? traits_type::to_int_type(*gptr()) : traits_type::eof();
    }

    pos_type seekoff(off_type delta, std::ios::seekdir dir, std::ios::openmode) override {
        if (dir == std::ios::cur && gptr()) {
            reader.seek(reader.tell() - (egptr() - gptr()));
        }
        reader.seek(delta, dir == std::ios::beg   ? io::Origin::begin
                           : dir == std::ios::end ? io::Origin::end
                                                  : io::Origin::current);
        setg(nullptr, nullptr, nullptr);
        return pos_type(reader.tell());
    }

    pos_type seekpos(pos_type pos, std::ios::openmode mode) override {
        return seekoff(pos, std::ios::beg, mode);
    }
};

struct Encoding {
    Type type;
    std::string_view ply, alias;
    char code;
};

constexpr Encoding types[]{
    {Type::u8, "uchar", "uint8", 'U'},    {Type::i8, "char", "int8", 'I'},
    {Type::u16, "ushort", "uint16", 'U'}, {Type::i16, "short", "int16", 'I'},
    {Type::u32, "uint", "uint32", 'U'},   {Type::i32, "int", "int32", 'I'},
    {Type::u64, "uint64", "uint64", 'U'}, {Type::i64, "int64", "int64", 'I'},
    {Type::f32, "float", "float32", 'F'}, {Type::f64, "double", "float64", 'F'}};

Type resolve(std::string_view name, size_t size = 0) {
    for (auto e : types) {
        if (size ? (name.size() == 1 && name[0] == e.code && size == tensor::width(e.type))
                 : (name == e.ply || name == e.alias)) {
            return e.type;
        }
    }
    throw Unsupported("Unsupported point property");
}

template <class T>
T number(std::string_view s) {
    T value{};
    auto [p, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || p != s.data() + s.size()) {
        throw Corrupt("Invalid point value");
    }
    return value;
}

struct Header {
    std::vector<Spec> fields;
    size_t count = 0;
    bool binary = false, big = false;
};

using Words = std::vector<std::string>;

Words line(std::istream &in, size_t &left) {
    std::string text;
    for (;;) {
        if (!left--) {
            throw std::length_error("Cloud header limit");
        }
        auto c = in.get();
        if (c == EOF) {
            throw Corrupt("Truncated point header");
        }
        if (c == '\n') {
            break;
        }
        text += static_cast<char>(c);
    }
    std::istringstream parser(text);
    return {std::istream_iterator<std::string>(parser), std::istream_iterator<std::string>()};
}

Header ply(std::istream &in, size_t left) {
    Header h;
    if (line(in, left) != Words{"ply"}) {
        throw Corrupt("Expected PLY");
    }
    bool vertices = false, format = false;
    for (;;) {
        auto w = line(in, left);
        if (w.empty() || w[0] == "comment" || w[0] == "obj_info") {
            continue;
        }
        if (w[0] == "format" && w.size() == 3 && w[2] == "1.0") {
            format = true;
            h.binary = w[1] != "ascii";
            h.big = w[1] == "binary_big_endian";
            if (h.binary && !h.big && w[1] != "binary_little_endian") {
                throw Unsupported("PLY encoding");
            }
        } else if (w[0] == "element" && w.size() == 3) {
            if (w[1] != "vertex" || vertices) {
                throw Unsupported("Use mesh for non-point PLY");
            }
            vertices = true;
            h.count = number<size_t>(w[2]);
        } else if (w[0] == "property" && vertices && w.size() == 3) {
            h.fields.push_back({w[2], resolve(w[1])});
        } else if (w[0] == "end_header" && format && vertices) {
            return h;
        } else {
            throw Unsupported("Invalid PLY point schema");
        }
    }
}

Header pcd(std::istream &in, size_t left) {
    std::map<std::string, Words> tags;
    for (;;) {
        auto w = line(in, left);
        if (w.empty() || w[0].starts_with("#")) {
            continue;
        }
        auto key = w.front();
        w.erase(w.begin());
        if (!tags.emplace(key, std::move(w)).second) {
            throw Corrupt("Repeated PCD key");
        }
        if (key == "DATA") {
            break;
        }
    }
    Header h;
    auto &fields = tags["FIELDS"], &sizes = tags["SIZE"], &kinds = tags["TYPE"],
         &counts = tags["COUNT"];
    if (fields.empty() || sizes.size() != fields.size() || kinds.size() != fields.size() ||
        (!counts.empty() && counts.size() != fields.size()) || tags["POINTS"].size() != 1) {
        throw Corrupt("PCD schema mismatch");
    }
    h.count = number<size_t>(tags["POINTS"][0]);
    if (tags.contains("WIDTH") || tags.contains("HEIGHT")) {
        if (tags["WIDTH"].size() != 1 || tags["HEIGHT"].size() != 1) {
            throw Corrupt("PCD dimensions");
        }
        auto height = number<size_t>(tags["HEIGHT"][0]);
        if (!height || h.count % height || h.count / height != number<size_t>(tags["WIDTH"][0])) {
            throw Corrupt("Inconsistent PCD dimensions");
        }
    }
    h.binary = tags["DATA"] == Words{"binary"};
    if (!h.binary && tags["DATA"] != Words{"ascii"}) {
        throw Unsupported("PCD encoding");
    }
    for (size_t i = 0; i < fields.size(); ++i) {
        auto width = number<size_t>(sizes[i]);
        if (!width) {
            throw Corrupt("Invalid PCD width");
        }
        h.fields.push_back(
            {fields[i], resolve(kinds[i], width), counts.empty() ? 1 : number<size_t>(counts[i])});
    }
    return h;
}

void validate(std::span<const Spec> specs) {
    std::set<std::string_view> names;
    for (auto &f : specs) {
        if (!f.components || f.name.empty() || f.name.find_first_of(" \t\r\n") != f.name.npos ||
            !names.insert(f.name).second) {
            throw Corrupt("Invalid point field");
        }
        if ((f.name == "x" || f.name == "y" || f.name == "z") && f.components != 1) {
            throw Corrupt("Non-scalar coordinate");
        }
    }
    if (!names.contains("x") || !names.contains("y") || !names.contains("z")) {
        throw Unsupported("Expected XYZ coordinates");
    }
}

void read_fields(std::istream &in, const Header &h, Points &out, const Limits &limits) {
    std::vector<std::span<std::byte>> columns;
    for (auto &field : out.fields) {
        columns.push_back(field.values.write().flat());
    }
    std::array<char, 128> token{};
    for (size_t i = 0; i < out.count; ++i) {
        if (!(i % 4096)) {
            limits.checkpoint();
        }
        for (size_t j = 0; j < h.fields.size(); ++j) {
            auto &f = h.fields[j];
            auto width = tensor::width(f.type);
            auto dst = columns[j].data() + i * width * f.components;
            for (size_t k = 0; k < f.components; ++k, dst += width) {
                if (h.binary) {
                    if (!in.read(reinterpret_cast<char *>(dst), width)) {
                        throw Corrupt("Truncated point data");
                    }
                    if (h.big != (std::endian::native == std::endian::big)) {
                        std::reverse(dst, dst + width);
                    }
                } else {
                    in >> std::ws;
                    size_t n = 0;
                    while (in.peek() != EOF &&
                           !std::isspace(static_cast<unsigned char>(in.peek()))) {
                        if (n == token.size()) {
                            throw Corrupt("Oversized point token");
                        }
                        token[n++] = static_cast<char>(in.get());
                    }
                    tensor::visit(f.type, [&]<class T>() {
                        if constexpr (std::is_arithmetic_v<T>) {
                            auto v = number<T>({token.data(), n});
                            std::memcpy(dst, &v, sizeof v);
                        }
                    });
                }
            }
        }
    }
}

std::string header(std::span<const Spec> fields, size_t count, bool ply) {
    std::ostringstream s;
    if (ply) {
        s << "ply\nformat binary_little_endian 1.0\nelement vertex " << count << '\n';
    } else {
        s << "VERSION .7\nFIELDS";
    }
    std::ostringstream sizes, kinds, counts;
    for (auto &f : fields) {
        auto e = std::ranges::find(types, f.type, &Encoding::type);
        if (e == std::end(types) ||
            (ply && (f.components != 1 || f.type == Type::i64 || f.type == Type::u64))) {
            throw Unsupported("Point output property");
        }
        if (ply) {
            s << "property " << e->ply << ' ' << f.name << '\n';
        } else {
            s << ' ' << f.name;
            sizes << ' ' << tensor::width(f.type);
            kinds << ' ' << e->code;
            counts << ' ' << f.components;
        }
    }
    if (ply) {
        s << "end_header\n";
    } else {
        s << "\nSIZE" << sizes.str() << "\nTYPE" << kinds.str() << "\nCOUNT" << counts.str()
          << "\nWIDTH " << count << "\nHEIGHT 1\nPOINTS " << count << "\nDATA binary\n";
    }
    return s.str();
}

} // namespace

Points allocate(std::span<const Spec> fields, uint64_t first, size_t count, const Limits &limits) {
    Points result{first, count, {}};
    size_t remaining = limits.decoded;
    for (auto &f : fields) {
        auto bytes = limits.check(f.components, tensor::width(f.type), remaining);
        remaining -= limits.check(count, bytes, remaining);
        tensor::Shape shape{count};
        if (f.components > 1) {
            shape.push_back(f.components);
        }
        result.fields.push_back({f.name, tensor::Tensor(f.type, shape, limits.decoded)});
    }
    return result;
}

} // namespace cloud

scene::Attributes Points::attributes(scene::Source source) const & {
    std::vector<scene::Field> columns;
    for (auto &f : fields) {
        columns.push_back({f.name, f.values.read()});
    }
    if (count && first > UINT64_MAX - (count - 1)) {
        throw std::overflow_error("Point index overflow");
    }
    std::vector<scene::Id> ids(count);
    std::iota(ids.begin(), ids.end(), first);
    return {source, count, std::move(columns), std::move(ids)};
}

void read_cloud(io::Reader reader, size_t batch, const PointSink &sink, const Limits &limits) {
    if (!batch || !sink) {
        throw std::invalid_argument("Invalid point delivery");
    }
    auto format = probe(reader, limits);
    cloud::Buffer buffer(reader, limits);
    std::istream stream(&buffer);
    stream.exceptions(std::ios::badbit);
    if (format == Format::las || format == Format::laz) {
        return cloud::las(stream, batch, sink, limits);
    }
    if (format != Format::ply && format != Format::pcd) {
        throw Unsupported("Unknown point format");
    }
    auto h = format == Format::ply ? cloud::ply(stream, limits.header)
                                   : cloud::pcd(stream, limits.header);
    cloud::validate(h.fields);
    limits.check(h.count, 1, limits.records);
    for (size_t i = 0; i < h.count;) {
        auto part = cloud::allocate(h.fields, i, std::min(batch, h.count - i), limits);
        cloud::read_fields(stream, h, part, limits);
        i += part.count;
        sink(std::move(part));
    }
}

Bytes encode_cloud(const Points &points, Format format, const Limits &limits, Quantization q) {
    limits.check(points.count, 1, limits.records);
    std::vector<cloud::Spec> specs;
    std::vector<std::span<const std::byte>> columns;
    size_t size = 0;
    for (auto &f : points.fields) {
        auto view = f.values.read();
        auto &shape = view.layout().shape();
        if (shape.empty() || shape.size() > 2 || shape[0] != points.count) {
            throw std::invalid_argument("Invalid point shape");
        }
        specs.push_back({f.name, view.dtype(), shape.size() == 1 ? 1 : shape[1]});
        columns.push_back(view.flat());
        size += limits.check(view.flat().size(), 1, limits.decoded - size);
    }
    cloud::validate(specs);
    if (format == Format::las || format == Format::laz) {
        return cloud::write_las(points, format == Format::laz, q, limits);
    }
    if (format != Format::ply && format != Format::pcd) {
        throw Unsupported("Point output format");
    }
    auto text = cloud::header(specs, points.count, format == Format::ply);
    limits.check(text.size(), 1, std::min(limits.header, limits.encoded));
    Bytes out(text.size() + limits.check(size, 1, limits.encoded - text.size()));
    std::memcpy(out.data(), text.data(), text.size());
    auto dst = out.data() + text.size();
    for (size_t i = 0; i < points.count; ++i) {
        if (!(i % 4096)) {
            limits.checkpoint();
        }
        for (size_t j = 0; j < columns.size(); ++j) {
            auto width = tensor::width(specs[j].type);
            auto n = width * specs[j].components;
            std::memcpy(dst, columns[j].data() + i * n, n);
            if constexpr (std::endian::native == std::endian::big) {
                for (size_t k = 0; k < n; k += width) {
                    std::reverse(dst + k, dst + k + width);
                }
            }
            dst += n;
        }
    }
    return out;
}

} // namespace didpix::media
