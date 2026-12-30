#include "array.hpp"
#include <didpix/tensor/size.hpp>
#include <didpix/tensor/copy.hpp>
#include <algorithm>
#include <array>
#include <charconv>
#include <cstring>

namespace didpix::media {

namespace {

using Type = tensor::DType;
using Order = tensor::Order;
constexpr std::pair<Type, std::string_view> types[]{
    {Type::boolean, "b1"}, {Type::i8, "i1"},  {Type::u8, "u1"},  {Type::i16, "i2"},
    {Type::u16, "u2"},     {Type::i32, "i4"}, {Type::u32, "u4"}, {Type::i64, "i8"},
    {Type::u64, "u8"},     {Type::f16, "f2"}, {Type::f32, "f4"}, {Type::f64, "f8"}};

void check(bool valid) {
    if (!valid) {
        throw Corrupt("Invalid NPY header");
    }
}

// Parse only the three literal fields in a numeric array header. Never
// evaluate Python or allocate according to an unchecked shape.
struct Header {
    std::string_view s;

    bool take(std::string_view token) {
        s.remove_prefix(std::min(s.size(), s.find_first_not_of(" \t\r\n")));
        if (!s.starts_with(token)) {
            return false;
        }
        s.remove_prefix(token.size());
        return true;
    }

    std::string_view text() {
        bool single = take("'");
        if (!single) {
            check(take("\""));
        }
        auto end = s.find(single ? '\'' : '"');
        check(end != s.npos);
        auto value = s.substr(0, end);
        s.remove_prefix(end + 1);
        return value;
    }

    tensor::Shape dimensions() {
        check(take("("));
        tensor::Shape shape;
        while (!take(")")) {
            size_t n = 0;
            auto [p, ec] = std::from_chars(s.data(), s.data() + s.size(), n);
            check(ec == std::errc{} && shape.size() < tensor::max_rank);
            shape.push_back(n);
            s.remove_prefix(p - s.data());
            if (!take(",")) {
                check(shape.size() > 1 && take(")"));
                break;
            }
        }
        return shape;
    }

    void dtype(ArrayInfo &info) {
        auto v = text();
        if (v.size() != 3) {
            throw Unsupported("NPY data type");
        }
        auto it = std::ranges::find_if(types, [&](auto x) { return x.second == v.substr(1); });
        if (it == std::end(types)) {
            throw Unsupported("NPY numeric type required");
        }
        info.type = it->first;
        if (v.front() == '>') {
            info.endian = std::endian::big;
        } else if (v.front() == '<') {
            info.endian = std::endian::little;
        } else {
            check(v.front() == '=' || (v.front() == '|' && tensor::width(info.type) == 1));
        }
    }

    ArrayInfo parse() {
        ArrayInfo info{};
        unsigned seen = 0;
        check(take("{"));
        while (!take("}")) {
            auto key = text();
            check(take(":"));
            if (key == "descr") {
                check(!(seen & 1));
                seen |= 1;
                dtype(info);
            } else if (key == "shape") {
                check(!(seen & 2));
                seen |= 2;
                info.shape = dimensions();
            } else if (key == "fortran_order") {
                check(!(seen & 4));
                seen |= 4;
                if (take("True")) {
                    info.order = Order::column;
                } else {
                    check(take("False"));
                }
            } else {
                throw Unsupported("Unknown NPY field");
            }
            if (!take(",")) {
                check(take("}"));
                break;
            }
        }
        check(seen == 7 && take("") && s.empty());
        return info;
    }
};

void swap_bytes(std::span<std::byte> bytes, size_t width, std::endian order, const Limits &limits) {
    if (width == 1 || order == std::endian::native) {
        return;
    }
    if (order != std::endian::little && order != std::endian::big) {
        throw std::invalid_argument("Unknown byte order");
    }
    for (size_t i = 0; i < bytes.size(); i += width) {
        if (!(i & 65535)) {
            limits.checkpoint();
        }
        std::ranges::reverse(bytes.subspan(i, width));
    }
}

struct Stream {
    size_t unread;
    const detail::ReadExact &read;

    size_t remaining() const { return unread; }

    void exact(std::span<std::byte> bytes, const std::stop_token &) {
        if (bytes.size() > unread) {
            throw std::out_of_range("Truncated NPY stream");
        }
        read(bytes);
        unread -= bytes.size();
    }
};

// Position the cursor at the first payload byte. A memory-backed header
// stays borrowed until parsing finishes. File headers use bounded storage.
template <class Reader>
ArrayInfo parse_npy(Reader &reader, const Limits &limits) {
    std::array<uint8_t, 12> h{};
    reader.exact(std::as_writable_bytes(std::span(h)).first(10), limits.stop);
    check(std::memcmp(h.data(), "\x93NUMPY", 6) == 0);
    if (h[6] < 1 || h[6] > 3 || h[7]) {
        throw Unsupported("NPY version");
    }
    if (h[6] > 1) {
        reader.exact(std::as_writable_bytes(std::span(h)).last(2), limits.stop);
    }
    auto length = h[8] + (uint32_t(h[9]) << 8) + (uint32_t(h[10]) << 16) + (uint32_t(h[11]) << 24);
    if (length > reader.remaining()) {
        throw std::out_of_range("Truncated NPY header");
    }
    limits.check(length, 1, limits.header);
    Bytes storage;
    std::span<const std::byte> header;
    if constexpr (std::is_same_v<Reader, io::Reader>) {
        if (auto bytes = reader.borrowed()) {
            header = bytes->first(length);
            reader.seek(reader.tell() + length);
        }
    }
    if (header.empty() && length) {
        storage.resize(length);
        reader.exact(storage, limits.stop);
        header = storage;
    }
    check(length && header.back() == std::byte{10});
    auto info = Header{{reinterpret_cast<const char *>(header.data()), length}}.parse();
    info.offset = uint64_t(length) + (h[6] == 1 ? 10 : 12);
    auto n = tensor::compact_size(info.shape, info.order).bytes(info.type);
    limits.check(n, 1, limits.decoded);
    check(n == reader.remaining());
    return info;
}

// The caller has checked that the unread suffix is exactly one payload.
template <class Reader>
tensor::Tensor read_payload(Reader &reader, ArrayInfo info, const Limits &limits) {
    limits.check(reader.remaining(), 1, limits.encoded);
    tensor::Tensor out(info.type, std::move(info.shape), limits.decoded, info.order);
    auto bytes = out.write().storage();
    reader.exact(bytes, limits.stop);
    swap_bytes(bytes, tensor::width(info.type), info.endian, limits);
    if (info.type == Type::boolean &&
        std::ranges::any_of(bytes, [](auto x) { return x > std::byte{1}; })) {
        throw Corrupt("Nonbinary array");
    }
    return out;
}

} // namespace

tensor::Tensor detail::stream_npy(size_t size, const ReadExact &read, const Limits &limits) {
    Stream input{size, read};
    auto info = parse_npy(input, limits);
    return read_payload(input, std::move(info), limits);
}

ArrayInfo inspect_npy(io::Reader reader, const Limits &limits) {
    return parse_npy(reader, limits);
}

tensor::Tensor raw(io::Reader reader, const ArrayInfo &info, const Limits &limits) {
    auto n = tensor::compact_size(info.shape, info.order).bytes(info.type);
    if (info.offset > reader.remaining() || reader.remaining() - info.offset != n) {
        throw Corrupt("Raw array size mismatch");
    }
    reader.seek(reader.tell() + info.offset);
    return read_payload(reader, info, limits);
}

tensor::Tensor npy(io::Reader input, const Limits &limits) {
    auto info = parse_npy(input, limits);
    return read_payload(input, std::move(info), limits);
}

Bytes encode_raw(tensor::View v, Order order, std::endian endian, const Limits &limits) {
    tensor::Layout layout(v.layout().shape(), order);
    Bytes out(limits.check(layout.bytes(v.dtype()), 1, limits.encoded));
    tensor::copy(v, {out, v.dtype(), layout}, limits.stop);
    swap_bytes(out, tensor::width(v.dtype()), endian, limits);
    return out;
}

Bytes encode_npy(tensor::View v, const Limits &limits) {
    auto it = std::ranges::find_if(types, [&](auto x) { return x.first == v.dtype(); });
    if (it == std::end(types)) {
        throw Unsupported("No portable NPY descriptor");
    }
    auto order =
        !v.layout().compact() && v.layout().compact(Order::column) ? Order::column : Order::row;
    std::string dict = "{'descr': '";
    dict += tensor::width(v.dtype()) == 1                ? '|'
            : std::endian::native == std::endian::little ? '<'
                                                         : '>';
    dict += it->second;
    dict += "', 'fortran_order': ";
    dict += order == Order::row ? "False" : "True";
    dict += ", 'shape': (";
    for (auto n : v.layout().shape()) {
        dict += std::to_string(n) + ", ";
    }
    dict += "), }";
    dict.append(63 - (10 + dict.size()) % 64, ' ');
    dict += '\n';
    limits.check(dict.size(), 1, std::min<size_t>(limits.header, 65535));
    auto start = limits.check(10 + dict.size(), 1, limits.encoded);
    auto n = limits.check(v.layout().bytes(v.dtype()), 1, limits.encoded - start);
    Bytes out(start + n);
    std::memcpy(out.data(), "\x93NUMPY\1\0", 8);
    out[8] = std::byte(dict.size() & 255);
    out[9] = std::byte(dict.size() >> 8);
    std::memcpy(out.data() + 10, dict.data(), dict.size());
    tensor::copy(
        v, {std::span(out).subspan(start), v.dtype(), tensor::Layout(v.layout().shape(), order)},
        limits.stop);
    return out;
}

} // namespace didpix::media
