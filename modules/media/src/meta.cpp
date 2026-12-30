#include <didpix/media/meta.hpp>
#include <array>
#include <algorithm>
#include <cstring>

namespace didpix::media {

namespace {

using namespace std::literals;
using Header = std::array<unsigned char, 16>;

std::uint32_t integer(const unsigned char *p, unsigned n, bool little = false) {
    std::uint32_t v = 0;
    for (unsigned i = 0; i < n; ++i) {
        v = (v << 8) | p[little ? n - 1 - i : i];
    }
    return v;
}

struct Scan {
    io::Reader reader;
    const Limits &limits;
    std::size_t inspected = 0;

    Header read(std::size_t n) {
        limits.check(n, 1, limits.header - inspected);
        if (n > reader.remaining() || n > 16) {
            throw Corrupt("Truncated metadata header");
        }
        Header out{};
        reader.exact(std::as_writable_bytes(std::span(out)).first(n), limits.stop);
        inspected += n;
        return out;
    }

    std::optional<unsigned> exif() {
        auto h = read(8);
        bool little = h[0] == 'I';
        if ((!little && h[0] != 'M') || h[0] != h[1] || integer(h.data() + 2, 2, little) != 42) {
            throw Corrupt("Invalid TIFF marker");
        }
        auto pos = integer(h.data() + 4, 4, little);
        if (pos < 8 || pos > reader.size()) {
            throw Corrupt("Invalid IFD offset");
        }
        reader.seek(pos);
        auto count = integer(read(2).data(), 2, little);
        limits.check(count, 1, limits.records);
        std::optional<unsigned> result;
        for (unsigned i = 0; i < count; ++i) {
            auto entry = read(12);
            auto p = entry.data();
            if (integer(p, 2, little) != 274) {
                continue;
            }
            auto v = integer(p + 8, 2, little);
            if (integer(p + 2, 2, little) != 3 || integer(p + 4, 4, little) != 1 || v < 1 ||
                v > 8 || (result && *result != v)) {
                throw Corrupt("Invalid EXIF orientation");
            }
            result = v;
        }
        return result;
    }
};

// TIFF directory offsets are relative to the TIFF header, even when the directory is embedded
// in an EXIF block.
class Directory {
    Scan scan;
    Metadata data;

public:
    Directory(io::Reader input, const Limits &limits, Format format)
        : scan{input.window({input.tell(), input.remaining()}), limits}, data{format, {}, {}, 0} {}

    Metadata inspect() {
        switch (data.format) {
        case Format::jpeg:
            jpeg();
            break;
        case Format::png:
            chunks(false);
            break;
        case Format::webp:
            chunks(true);
            break;
        default:
            throw Unsupported("No metadata profile for this format");
        }
        data.inspected = scan.inspected;
        return std::move(data);
    }

private:
    void add(Tag tag, std::uint64_t pos, std::uint64_t size) {
        scan.limits.check(data.segments.size() + 1, 1, scan.limits.records);
        data.segments.push_back({tag, pos, size});
        if (tag != Tag::exif) {
            return;
        }
        Scan nested{scan.reader.window({pos, size}), scan.limits, scan.inspected};
        auto value = nested.exif();
        scan.inspected = nested.inspected;
        if (value && data.orientation && value != data.orientation) {
            throw Corrupt("Conflicting orientation");
        }
        if (value) {
            data.orientation = value;
        }
    }

    void jpeg() {
        auto &r = scan.reader;
        r.seek(2);
        for (;;) {
            if (scan.read(1)[0] != 255) {
                throw Corrupt("Invalid JPEG marker");
            }
            auto kind = scan.read(1)[0];
            while (kind == 255) {
                kind = scan.read(1)[0];
            }
            if (kind == 0xda || kind == 0xd9) {
                return;
            }
            if (kind == 1 || (kind >= 0xd0 && kind <= 0xd7)) {
                continue;
            }
            auto length = integer(scan.read(2).data(), 2);
            if (length < 2 || length - 2 > r.remaining()) {
                throw Corrupt("Invalid JPEG length");
            }
            auto n = length - 2;
            auto pos = r.tell();
            if (kind >= 0xe0 && kind <= 0xef) {
                auto prefix = scan.read(std::min(n, 16u));
                std::string_view name(reinterpret_cast<const char *>(prefix.data()),
                                      std::min(n, 16u));
                if (kind == 0xe1 && name.starts_with("Exif\0\0"sv)) {
                    add(Tag::exif, pos + 6, n - 6);
                } else if (kind == 0xe2 && name.starts_with("ICC_PROFILE\0"sv)) {
                    add(Tag::icc, pos + 12, n - 12);
                } else if (kind == 0xe1 && name.starts_with("http://ns.adobe.")) {
                    add(Tag::xmp, pos, n);
                } else {
                    add(Tag::other, pos, n);
                }
            } else if (kind == 0xfe) {
                add(Tag::text, pos, n);
            }
            r.seek(pos + n);
        }
    }

    void chunks(bool webp) {
        auto &r = scan.reader;
        r.seek(webp ? 12 : 8);
        while (r.remaining()) {
            auto h = scan.read(8);
            auto n = integer(h.data() + (webp ? 4 : 0), 4, webp);
            auto pos = r.tell();
            std::string_view name(reinterpret_cast<const char *>(h.data() + (webp ? 0 : 4)), 4);
            auto pad = webp ? n % 2 : 4u;
            if (std::uint64_t(n) + pad > r.remaining()) {
                throw Corrupt("Truncated image chunk");
            }
            if (name == "EXIF" || name == "eXIf") {
                bool prefix = false;
                if (webp && n >= 6) {
                    auto bytes = scan.read(6);
                    prefix = std::memcmp(bytes.data(), "Exif\0\0", 6) == 0;
                }
                add(Tag::exif, pos + (prefix ? 6 : 0), n - (prefix ? 6 : 0));
            } else if (name == "ICCP" || name == "iCCP") {
                add(Tag::icc, pos, n);
            } else if (name == "XMP ") {
                add(Tag::xmp, pos, n);
            } else if (name == "sRGB") {
                add(Tag::srgb, pos, n);
            } else if (name == "gAMA") {
                add(Tag::gamma, pos, n);
            } else if (name == "tEXt" || name == "iTXt" || name == "zTXt") {
                add(Tag::text, pos, n);
            }
            r.seek(pos + n + pad);
            if (!webp && name == "IEND") {
                return;
            }
        }
        if (!webp) {
            throw Corrupt("Missing PNG end");
        }
    }
};

} // namespace

std::optional<unsigned> orientation(io::Reader input, const Limits &limits) {
    return Scan{input.window({input.tell(), input.remaining()}), limits}.exif();
}

Metadata metadata(io::Reader source, const Limits &limits) {
    return Directory(source, limits, probe(source, limits)).inspect();
}

Metadata metadata(const EncodedImage &source) {
    source.limits().checkpoint();
    return Directory(io::Reader(source.bytes()), source.limits(), source.format()).inspect();
}

Bytes payload(io::Reader source, Segment part, const Limits &limits) {
    auto window = source.window({source.tell(), source.remaining()});
    return window.window({part.offset, part.size}).take(part.size, limits.header, limits.stop);
}

} // namespace didpix::media
