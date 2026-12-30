#include <didpix/media/image.hpp>
#include <didpix/tensor/size.hpp>
#include <spng.h>
#include <turbojpeg.h>
#include <webp/decode.h>
#include <webp/encode.h>
#include <climits>
#include <memory>
#include <algorithm>

namespace didpix::media {

namespace {

using Color = img::Format;
using Type = tensor::DType;
using Data = std::span<const std::byte>;

tensor::Shape shape(ImageInfo info) {
    if (!info.width || !info.height || info.height > INT_MAX ||
        info.width > INT_MAX / (tensor::width(info.type) * img::channels(info.color))) {
        throw Corrupt("Invalid raster dimensions");
    }
    tensor::Shape s{info.height, info.width};
    if (info.color != Color::gray) {
        s.push_back(img::channels(info.color));
    }
    return s;
}

Image allocate(ImageInfo info, const Limits &limits) {
    limits.checkpoint();
    return {info, tensor::Tensor(info.type, shape(info), limits.decoded)};
}

void png_ok(int status) {
    if (status) {
        throw Corrupt(spng_strerror(status));
    }
}

using Png = std::unique_ptr<spng_ctx, decltype(&spng_ctx_free)>;

Png png_context(int flags) {
    Png p(spng_ctx_new(flags), spng_ctx_free);
    if (!p) {
        throw std::bad_alloc();
    }
    return p;
}

struct PngReader {
    Png ctx = png_context(0);
    int format = SPNG_FMT_PNG;
    ImageInfo info{};

    PngReader(Data data, const Limits &limits) {
        auto p = ctx.get();
        png_ok(spng_set_chunk_limits(p, limits.header, limits.header));
        png_ok(spng_set_png_buffer(p, data.data(), data.size()));
        spng_ihdr h{};
        png_ok(spng_get_ihdr(p, &h));
        spng_trns trns{};
        auto status = spng_get_trns(p, &trns);
        if (status != SPNG_ECHUNKAVAIL) {
            png_ok(status);
        }
        info = {h.width, h.height, Color::rgb, h.bit_depth == 16 ? Type::u16 : Type::u8};
        if (!status || h.color_type == 4 || h.color_type == 6) {
            info.color = Color::rgba;
            format = h.bit_depth == 16 ? SPNG_FMT_RGBA16 : SPNG_FMT_RGBA8;
        } else if (h.color_type == 3) {
            format = SPNG_FMT_RGB8;
        } else if (h.color_type == 0) {
            info.color = Color::gray;
            if (h.bit_depth < 8) {
                format = SPNG_FMT_G8;
            }
        }
    }

    Image decode(const Limits &limits) {
        auto out = allocate(info, limits);
        auto dst = out.pixels.write().flat();
        png_ok(spng_decode_image(ctx.get(), dst.data(), dst.size(), format, SPNG_DECODE_TRNS));
        png_ok(spng_decode_chunks(ctx.get()));
        limits.checkpoint();
        return out;
    }
};

struct Jpeg {
    tjhandle handle;

    explicit Jpeg(int mode) : handle(tj3Init(mode)) {
        if (!handle) {
            throw std::bad_alloc();
        }
    }

    ~Jpeg() { tj3Destroy(handle); }

    Jpeg(const Jpeg &) = delete;

    void check(int result) const {
        if (result) {
            throw Corrupt(tj3GetErrorStr(handle));
        }
    }

    ImageInfo header(Data b) const {
        check(tj3Set(handle, TJPARAM_STOPONWARNING, 1));
        check(tj3DecompressHeader(handle, reinterpret_cast<const unsigned char *>(b.data()),
                                  b.size()));
        int space = tj3Get(handle, TJPARAM_COLORSPACE);
        if (space == TJCS_CMYK || space == TJCS_YCCK || tj3Get(handle, TJPARAM_PRECISION) != 8) {
            throw Unsupported("JPEG color or precision");
        }
        return {static_cast<unsigned>(tj3Get(handle, TJPARAM_JPEGWIDTH)),
                static_cast<unsigned>(tj3Get(handle, TJPARAM_JPEGHEIGHT)),
                space == TJCS_GRAY ? Color::gray : Color::rgb, Type::u8};
    }
};

ImageInfo webp_header(Data b) {
    WebPBitstreamFeatures f{};
    if (WebPGetFeatures(reinterpret_cast<const uint8_t *>(b.data()), b.size(), &f) !=
        VP8_STATUS_OK) {
        throw Corrupt("Invalid WebP header");
    }
    if (f.has_animation) {
        throw Unsupported("Animated WebP");
    }
    return {static_cast<unsigned>(f.width), static_cast<unsigned>(f.height),
            f.has_alpha ? Color::rgba : Color::rgb, Type::u8};
}

struct Writer {
    Bytes out;
    const Limits &limits;
    std::exception_ptr failure;

    static int append(spng_ctx *, void *user, void *src, size_t n) noexcept {
        return write(user, src, n);
    }

    static int write(void *user, const void *src, size_t n) noexcept {
        auto &w = *static_cast<Writer *>(user);
        try {
            w.limits.check(n, 1, w.limits.encoded - w.out.size());
            auto p = static_cast<const std::byte *>(src);
            w.out.insert(w.out.end(), p, p + n);
            return 0;
        } catch (...) {
            w.failure = std::current_exception();
            return SPNG_IO_ERROR;
        }
    }
};

Bytes png_encode(img::View src, const Limits &limits) {
    Writer writer{{}, limits, {}};
    auto p = png_context(SPNG_CTX_ENCODER);
    png_ok(spng_set_png_stream(p.get(), Writer::append, &writer));
    spng_ihdr h{};
    h.width = src.cols();
    h.height = src.rows();
    h.bit_depth = src.dtype() == Type::u16 ? 16 : 8;
    h.color_type = src.format() == Color::gray ? 0 : src.format() == Color::rgb ? 2 : 6;
    png_ok(spng_set_ihdr(p.get(), &h));
    auto status = spng_encode_image(p.get(), nullptr, 0, SPNG_FMT_PNG,
                                    SPNG_ENCODE_PROGRESSIVE | SPNG_ENCODE_FINALIZE);
    for (int y = 0; y < src.rows() && !status; ++y) {
        limits.checkpoint();
        auto row = src.row(y);
        status = spng_encode_row(p.get(), row.data(), row.size());
    }
    if (writer.failure) {
        std::rethrow_exception(writer.failure);
    }
    if (status != SPNG_EOI) {
        png_ok(status);
    }
    return std::move(writer.out);
}

// The simple WebP lossless API discards RGB under fully transparent pixels.
// Preserve that evidence and send compressed chunks directly to the bounded sink.
Bytes webp_encode(img::View src, const uint8_t *data, int pitch, Encoding e, const Limits &limits) {
    WebPConfig config;
    WebPPicture pic;
    if (!WebPConfigInit(&config) || !WebPPictureInit(&pic)) {
        throw Unsupported("Incompatible WebP library");
    }
    std::unique_ptr<WebPPicture, decltype(&WebPPictureFree)> guard(&pic, WebPPictureFree);
    config.exact = 1;
    config.lossless = e.lossless;
    config.quality = static_cast<float>(e.quality);
    pic.width = src.cols();
    pic.height = src.rows();
    pic.use_argb = e.lossless;
    Writer writer{{}, limits, {}};
    pic.custom_ptr = &writer;
    pic.writer = [](const uint8_t *bytes, size_t size, const WebPPicture *picture) {
        return Writer::write(picture->custom_ptr, bytes, size) == 0 ? 1 : 0;
    };
    auto import_pixels = src.format() == Color::rgba ? WebPPictureImportRGBA : WebPPictureImportRGB;
    if (!import_pixels(&pic, data, pitch) || !WebPEncode(&config, &pic)) {
        if (writer.failure) {
            std::rethrow_exception(writer.failure);
        }
        throw Corrupt("WebP encode failed");
    }
    return std::move(writer.out);
}

Bytes compress(img::View src, Encoding e, const Limits &limits) {
    const auto *data = reinterpret_cast<const uint8_t *>(src.bytes().data());
    uint8_t *raw = nullptr;
    size_t n = 0;
    const int pitch = static_cast<int>(src.step());
    std::unique_ptr<void, decltype(&tj3Free)> owner(nullptr, tj3Free);
    if (e.format == Format::jpeg) {
        if (src.format() == Color::rgba || e.lossless) {
            throw Unsupported("JPEG requires explicit lossy RGB or gray");
        }
        Jpeg codec(TJINIT_COMPRESS);
        codec.check(tj3Set(codec.handle, TJPARAM_QUALITY, e.quality));
        bool gray = src.format() == Color::gray;
        codec.check(tj3Set(codec.handle, TJPARAM_SUBSAMP, gray ? TJSAMP_GRAY : TJSAMP_444));
        int status = tj3Compress8(codec.handle, data, src.cols(), pitch, src.rows(),
                                  gray ? TJPF_GRAY : TJPF_RGB, &raw, &n);
        owner.reset(raw);
        codec.check(status);
    } else if (e.format == Format::webp && src.format() != Color::gray) {
        return webp_encode(src, data, pitch, e, limits);
    } else {
        throw Unsupported("Image output profile");
    }
    limits.check(n, 1, limits.encoded);
    auto first = reinterpret_cast<const std::byte *>(raw);
    return {first, first + n};
}

} // namespace

std::size_t ImageInfo::size() const {
    return tensor::compact_size(shape(*this)).bytes(type);
}

Capabilities image_capabilities(Format format) {
    bool ok = format == Format::png || format == Format::jpeg || format == Format::webp;
    return {ok, ok};
}

ImageInfo inspect_image(io::Reader input, const Limits &limits) {
    Input prefix(
        input.window({input.tell(), std::min<std::uint64_t>(input.remaining(), limits.header)}),
        limits);
    auto b = prefix.bytes();
    switch (probe(io::Reader(b), limits)) {
    case Format::png:
        return PngReader(b, limits).info;
    case Format::jpeg:
        return Jpeg(TJINIT_DECOMPRESS).header(b);
    case Format::webp:
        return webp_header(b);
    default:
        throw Unsupported("Unknown still image");
    }
}

Image decode_image(io::Reader input, const Limits &limits) {
    limits.check(input.remaining(), 1, limits.encoded);
    return decode_image(EncodedImage(input, limits));
}

Image decode_image(const EncodedImage &encoded) {
    const auto &limits = encoded.limits();
    limits.checkpoint();
    const auto f = encoded.format();
    auto b = encoded.bytes();
    if (f == Format::png) {
        return PngReader(b, limits).decode(limits);
    }
    auto p = reinterpret_cast<const uint8_t *>(b.data());
    if (f == Format::jpeg) {
        Jpeg codec(TJINIT_DECOMPRESS);
        auto out = allocate(codec.header(b), limits);
        auto dst = out.pixels.write().flat();
        codec.check(tj3Decompress8(codec.handle, p, b.size(),
                                   reinterpret_cast<uint8_t *>(dst.data()), 0,
                                   out.info.color == Color::gray ? TJPF_GRAY : TJPF_RGB));
        limits.checkpoint();
        return out;
    }
    if (f != Format::webp) {
        throw Unsupported("Unknown still image");
    }
    auto out = allocate(webp_header(b), limits);
    auto dst = out.pixels.write().flat();
    auto decode = out.info.color == Color::rgb ? WebPDecodeRGBInto : WebPDecodeRGBAInto;
    if (!decode(p, b.size(), reinterpret_cast<uint8_t *>(dst.data()), dst.size(),
                static_cast<int>(out.view().step()))) {
        throw Corrupt("WebP decode failed");
    }
    limits.checkpoint();
    return out;
}

Bytes encode_image(img::View src, Encoding e, const Limits &limits) {
    limits.checkpoint();
    if (e.quality < 1 || e.quality > 100) {
        throw std::invalid_argument("Quality outside 1..100");
    }
    if (src.format() != Color::gray && src.format() != Color::rgb && src.format() != Color::rgba) {
        throw Unsupported("Explicit color conversion required");
    }
    if (src.dtype() == Type::f32 || src.step() > INT_MAX) {
        throw Unsupported("Image precision or pitch");
    }
    if (e.format == Format::png) {
        return png_encode(src, limits);
    }
    if (src.dtype() != Type::u8) {
        throw Unsupported("Eight-bit input required");
    }
    return compress(src, e, limits);
}

} // namespace didpix::media
