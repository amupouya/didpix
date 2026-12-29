#include "cloud.hpp"
#include <laszip/laszip_api.h>
#include <didpix/tensor/cast.hpp>
#include <cmath>
#include <cstring>
#include <utility>
#include <algorithm>

namespace didpix::media::cloud {

namespace {

void check(int status) {
    if (status) {
        throw Corrupt("LASzip operation failed");
    }
}

struct Handle {
    laszip_POINTER ptr = nullptr;
    laszip_header_struct *header = nullptr;
    laszip_point_struct *point = nullptr;

    Handle() { check(laszip_create(&ptr)); }

    void bind() {
        check(laszip_get_header_pointer(ptr, &header));
        check(laszip_get_point_pointer(ptr, &point));
    }

    // Also finish the codec when validation, cancellation or a caller sink throws.
    using Close = decltype(&laszip_close_reader);
    Close close = nullptr;

    void finish() {
        auto fn = std::exchange(close, nullptr);
        check(fn(ptr));
    }

    ~Handle() {
        if (close) {
            close(ptr);
        }
        laszip_destroy(ptr);
    }

    Handle(const Handle &) = delete;
};

// LASzip seeks backwards to patch counts and chunk offsets. Limit growth
// before every write and keep the high-water mark independent of the cursor.
class Output : public std::streambuf {
    const Limits &limits;
    size_t at = 0;

public:
    Bytes bytes;
    bool exceeded = false;

    explicit Output(const Limits &bounds) : limits(bounds) {}

    std::streamsize xsputn(const char *s, std::streamsize n) override {
        if (n < 0 || uint64_t(n) > limits.encoded - at) {
            exceeded = true;
            return 0;
        }
        if (at + n > bytes.size()) {
            bytes.resize(at + n);
        }
        if (n) {
            std::memcpy(bytes.data() + at, s, n);
        }
        at += n;
        return n;
    }

    int_type overflow(int_type ch) override {
        if (ch == traits_type::eof()) {
            return traits_type::not_eof(ch);
        }
        char c = static_cast<char>(ch);
        return xsputn(&c, 1) ? ch : traits_type::eof();
    }

    pos_type seekoff(off_type delta, std::ios::seekdir dir, std::ios::openmode) override {
        auto base = dir == std::ios::beg ? 0 : dir == std::ios::end ? bytes.size() : at;
        auto dest = base + delta;
        if (dest > bytes.size()) {
            return pos_type(-1);
        }
        at = dest;
        return pos_type(dest);
    }

    pos_type seekpos(pos_type pos, std::ios::openmode mode) override {
        return seekoff(pos, std::ios::beg, mode);
    }
};

std::vector<Spec> schema(int format, int extra) {
    std::vector<Spec> fields{{"x", Type::f64},
                             {"y", Type::f64},
                             {"z", Type::f64},
                             {"intensity", Type::u16},
                             {"return", Type::u8},
                             {"returns", Type::u8},
                             {"classification", Type::u8},
                             {"flags", Type::u8},
                             {"angle", Type::i16},
                             {"user", Type::u8},
                             {"source", Type::u16}};
    if (format == 1 || format == 3 || format >= 6) {
        fields.push_back({"time", Type::f64});
    }
    if (format == 2 || format == 3 || format >= 7) {
        fields.push_back({"rgb", Type::u16, 3});
    }
    if (format == 8) {
        fields.push_back({"nir", Type::u16});
    }
    if (extra > 0) {
        fields.push_back({"extra", Type::u8, size_t(extra)});
    }
    return fields;
}

void decode(Handle &h, int fmt, Points &out, const Limits &limits) {
    std::vector<std::byte *> columns;
    for (auto &field : out.fields) {
        columns.push_back(field.values.write().flat().data());
    }
    bool modern = fmt >= 6;
    for (size_t i = 0; i < out.count; ++i) {
        if (!(i % 4096)) {
            limits.checkpoint();
        }
        check(laszip_read_point(h.ptr));
        double xyz[3];
        check(laszip_get_coordinates(h.ptr, xyz));
        auto &p = *h.point;
        size_t col = 0;
        auto put = [&](auto v) { std::memcpy(columns[col++] + i * sizeof(v), &v, sizeof(v)); };
        for (auto value : xyz) {
            put(value);
        }
        put(p.intensity);
        put(uint8_t(modern ? p.extended_return_number : p.return_number));
        put(uint8_t(modern ? p.extended_number_of_returns : p.number_of_returns));
        put(uint8_t(modern ? p.extended_classification : p.classification));
        auto flags = modern ? p.extended_classification_flags | (p.extended_scanner_channel << 4)
                            : p.synthetic_flag | (p.keypoint_flag << 1) | (p.withheld_flag << 2);
        put(uint8_t(flags | (p.scan_direction_flag << 6) | (p.edge_of_flight_line << 7)));
        put(int16_t(modern ? p.extended_scan_angle : p.scan_angle_rank));
        put(p.user_data);
        put(p.point_source_ID);
        if (fmt == 1 || fmt == 3 || modern) {
            put(p.gps_time);
        }
        if (fmt == 2 || fmt == 3 || fmt >= 7) {
            std::memcpy(columns[col++] + i * 6, p.rgb, 6);
        }
        if (fmt == 8) {
            put(p.rgb[3]);
        }
        if (p.num_extra_bytes) {
            std::memcpy(columns[col] + i * p.num_extra_bytes, p.extra_bytes, p.num_extra_bytes);
        }
    }
}

struct Column {
    tensor::View view;
    std::span<const std::byte> bytes;

    double value(size_t i) const {
        double result = 0;
        tensor::visit(view.dtype(), [&]<class T>() {
            result = static_cast<double>(tensor::load<T>(bytes.data() + i * sizeof(T)));
        });
        return result;
    }
};

void fill(const Points &in, Handle &h, Quantization q, const Limits &limits) {
    auto specs = schema(3, 0);
    std::array<std::optional<Column>, 13> columns;
    for (auto &f : in.fields) {
        auto it = std::ranges::find(specs, f.name, &Spec::name);
        if (it == specs.end()) {
            throw Unsupported("Unrepresentable LAS attribute");
        }
        auto v = f.values.read();
        if (v.layout().size() != in.count * it->components) {
            throw Unsupported("LAS field width");
        }
        columns[it - specs.begin()] = Column{v, v.flat()};
    }
    for (size_t i = 0; i < in.count; ++i) {
        if (!(i % 4096)) {
            limits.checkpoint();
        }
        auto value = [&](int id, int max, int min = 0) {
            auto x = columns[id] ? columns[id]->value(i) : 0.;
            if (!std::isfinite(x) || x < min || x > max || std::trunc(x) != x) {
                throw Unsupported("LAS integer range");
            }
            return static_cast<int>(x);
        };
        auto &p = *h.point;
        int32_t coords[3];
        for (int j = 0; j < 3; ++j) {
            double x = std::round((columns[j]->value(i) - q.offset[j]) / q.step[j]);
            if (!(x >= INT32_MIN && x <= INT32_MAX)) {
                throw Unsupported("LAS coordinate range");
            }
            coords[j] = int32_t(x);
        }
        p.X = coords[0];
        p.Y = coords[1];
        p.Z = coords[2];
        p.intensity = value(3, 65535);
        p.return_number = columns[4] ? value(4, 7) : 1;
        p.number_of_returns = columns[5] ? value(5, 7) : 1;
        p.classification = value(6, 31);
        auto flags = value(7, 255);
        if (flags & 56) {
            throw Unsupported("LAS 1.4 flags");
        }
        p.synthetic_flag = flags & 1;
        p.keypoint_flag = (flags >> 1) & 1;
        p.withheld_flag = (flags >> 2) & 1;
        p.scan_direction_flag = (flags >> 6) & 1;
        p.edge_of_flight_line = flags >> 7;
        p.scan_angle_rank = value(8, 127, -128);
        p.user_data = value(9, 255);
        p.point_source_ID = value(10, 65535);
        p.gps_time = columns[11] ? columns[11]->value(i) : 0;
        if (columns[12]) {
            if (columns[12]->view.dtype() != Type::u16) {
                throw Unsupported("LAS RGB requires uint16");
            }
            std::memcpy(p.rgb, columns[12]->bytes.data() + 6 * i, 6);
        }
        check(laszip_write_point(h.ptr));
        check(laszip_update_inventory(h.ptr));
    }
}

} // namespace

void las(std::istream &input, size_t batch, const PointSink &sink, const Limits &limits) {
    Handle h;
    laszip_BOOL compressed = 0;
    check(laszip_open_reader_stream(h.ptr, input, &compressed));
    h.close = laszip_close_reader;
    h.bind();
    int fmt = h.header->point_data_format & 63;
    if (fmt == 4 || fmt == 5 || fmt > 8) {
        throw Unsupported("LAS waveform records");
    }
    auto count = h.header->number_of_point_records ? uint64_t(h.header->number_of_point_records)
                                                   : h.header->extended_number_of_point_records;
    limits.check(count, 1, limits.records);
    auto fields = schema(fmt, h.point->num_extra_bytes);
    for (size_t i = 0; i < count;) {
        auto part = allocate(fields, i, std::min<size_t>(batch, count - i), limits);
        decode(h, fmt, part, limits);
        i += part.count;
        sink(std::move(part));
    }
    h.finish();
}

Bytes write_las(const Points &points, bool compress, Quantization q, const Limits &limits) {
    limits.check(points.count, 1, UINT32_MAX);
    limits.check(227, 1, limits.encoded);
    for (int j = 0; j < 3; ++j) {
        if (!(q.step[j] > 0 && std::isfinite(q.step[j]) && std::isfinite(q.offset[j]))) {
            throw std::invalid_argument("Invalid LAS lattice");
        }
    }
    Output buffer(limits);
    std::ostream stream(&buffer);
    Handle h;
    h.bind();
    auto &head = *h.header;
    head.version_major = 1;
    head.version_minor = 2;
    head.header_size = head.offset_to_point_data = 227;
    head.point_data_format = 3;
    head.point_data_record_length = 34;
    head.number_of_point_records = points.count;
    head.x_scale_factor = q.step[0];
    head.y_scale_factor = q.step[1];
    head.z_scale_factor = q.step[2];
    head.x_offset = q.offset[0];
    head.y_offset = q.offset[1];
    head.z_offset = q.offset[2];
    try {
        check(laszip_open_writer_stream(h.ptr, stream, compress, 0));
        h.close = laszip_close_writer;
        fill(points, h, q, limits);
        h.finish();
    } catch (...) {
        if (!buffer.exceeded) {
            throw;
        }
    }
    if (buffer.exceeded) {
        throw std::length_error("LAS output limit");
    }
    return std::move(buffer.bytes);
}

} // namespace didpix::media::cloud
