#include <didpix/media/tiff.hpp>
#include <tiffio.h>
#include <algorithm>
#include <cstring>
#include <limits>

namespace didpix::media {

namespace {

using Type = tensor::DType;
using Color = img::Format;

// No exception may unwind through libtiff. Retain the first failed operation
// and rethrow it even when the codec treats a short read as recoverable.
struct Stream {
    io::Reader input;
    Limits limits;
    Bytes output;
    std::uint64_t cursor = 0;
    bool writing = false;
    std::exception_ptr error = {};

    template <class T, class F>
    static T guard(thandle_t handle, T fail, F op) noexcept {
        auto &s = *static_cast<Stream *>(handle);
        if (s.error) {
            return fail;
        }
        try {
            s.limits.checkpoint();
            return op(s);
        } catch (...) {
            s.error = std::current_exception();
            return fail;
        }
    }

    void check(bool ok) const {
        if (error) {
            std::rethrow_exception(error);
        }
        if (!ok) {
            throw Corrupt("Invalid TIFF stream");
        }
    }

    static tmsize_t read(thandle_t h, void *dst, tmsize_t n) {
        return guard<tmsize_t>(h, -1, [&](Stream &s) {
            if (n < 0) {
                throw Corrupt("Negative TIFF read");
            }
            if (!s.writing) {
                return s.input.read({static_cast<std::byte *>(dst), static_cast<size_t>(n)},
                                    s.limits.stop);
            }
            auto size = std::min<std::uint64_t>(
                n, s.output.size() - std::min<std::uint64_t>(s.output.size(), s.cursor));
            if (size) {
                std::memcpy(dst, s.output.data() + s.cursor, size);
            }
            s.cursor += size;
            return size_t(size);
        });
    }

    static tmsize_t write(thandle_t h, void *src, tmsize_t n) {
        return guard<tmsize_t>(h, -1, [&](Stream &s) {
            if (!s.writing || n < 0) {
                throw Corrupt("Invalid TIFF write");
            }
            s.limits.check(n, 1, s.limits.encoded - s.cursor);
            auto end = static_cast<size_t>(s.cursor + n);
            if (end > s.output.size()) {
                s.output.resize(end);
            }
            if (n) {
                std::memcpy(s.output.data() + s.cursor, src, n);
            }
            s.cursor = end;
            return n;
        });
    }

    static toff_t size(thandle_t h) {
        auto &s = *static_cast<Stream *>(h);
        return s.writing ? s.output.size() : s.input.size();
    }

    static toff_t seek(thandle_t h, toff_t offset, int origin) {
        return guard<toff_t>(h, toff_t(-1), [&](Stream &s) {
            auto base = origin == SEEK_SET   ? 0
                        : origin == SEEK_END ? size(h)
                        : s.writing          ? s.cursor
                                             : s.input.tell();
            auto pos = base + offset;
            if (s.writing) {
                s.limits.check(pos, 1, s.limits.encoded);
                s.cursor = pos;
            } else {
                s.input.seek(pos);
            }
            return pos;
        });
    }
};

using Handle = std::unique_ptr<TIFF, decltype(&TIFFClose)>;

Handle open(Stream &s, const char *mode) {
    std::unique_ptr<TIFFOpenOptions, decltype(&TIFFOpenOptionsFree)> opts(TIFFOpenOptionsAlloc(),
                                                                          TIFFOpenOptionsFree);
    if (!opts) {
        throw std::bad_alloc();
    }
    TIFFOpenOptionsSetMaxSingleMemAlloc(opts.get(),
                                        std::min<std::size_t>(PTRDIFF_MAX, s.limits.decoded));
    Handle tif(TIFFClientOpenExt(
                   "media", mode, &s, Stream::read, Stream::write, Stream::seek,
                   [](thandle_t) { return 0; }, Stream::size, nullptr, nullptr, opts.get()),
               TIFFClose);
    s.check(bool(tif));
    return tif;
}

Page describe(TIFF *t) {
    Page p{};
    std::uint16_t bits, kind, layout, photo, n, o;
    if (!TIFFGetField(t, TIFFTAG_IMAGEWIDTH, &p.width) ||
        !TIFFGetField(t, TIFFTAG_IMAGELENGTH, &p.height) ||
        !TIFFGetField(t, TIFFTAG_PHOTOMETRIC, &photo)) {
        throw Corrupt("Missing TIFF geometry");
    }
    TIFFGetFieldDefaulted(t, TIFFTAG_SAMPLESPERPIXEL, &n);
    TIFFGetFieldDefaulted(t, TIFFTAG_BITSPERSAMPLE, &bits);
    TIFFGetFieldDefaulted(t, TIFFTAG_SAMPLEFORMAT, &kind);
    TIFFGetFieldDefaulted(t, TIFFTAG_PLANARCONFIG, &layout);
    TIFFGetFieldDefaulted(t, TIFFTAG_ORIENTATION, &o);
    if (layout != PLANARCONFIG_CONTIG ||
        !((kind == SAMPLEFORMAT_UINT && (bits == 8 || bits == 16)) ||
          (kind == SAMPLEFORMAT_IEEEFP && bits == 32))) {
        throw Unsupported("TIFF sample layout");
    }
    if (n == 1 && photo == PHOTOMETRIC_MINISBLACK) {
        p.color = Color::gray;
    } else if (n == 3 && photo == PHOTOMETRIC_RGB) {
        p.color = Color::rgb;
    } else if (n == 4 && photo == PHOTOMETRIC_RGB) {
        uint16_t count = 0, *extra = nullptr;
        if (!TIFFGetField(t, TIFFTAG_EXTRASAMPLES, &count, &extra) || count != 1 ||
            *extra != EXTRASAMPLE_UNASSALPHA) {
            throw Unsupported("TIFF alpha mode");
        }
        p.color = Color::rgba;
    } else {
        throw Unsupported("TIFF photometric interpretation");
    }
    p.type = bits == 8 ? Type::u8 : bits == 16 ? Type::u16 : Type::f32;
    p.orientation = o;
    p.tiled = TIFFIsTiled(t);
    if (p.tiled) {
        TIFFGetField(t, TIFFTAG_TILEWIDTH, &p.block_width);
        TIFFGetField(t, TIFFTAG_TILELENGTH, &p.block_height);
    } else {
        p.block_width = p.width;
        TIFFGetFieldDefaulted(t, TIFFTAG_ROWSPERSTRIP, &p.block_height);
        p.block_height = std::min(p.height, p.block_height);
    }
    if (!p.block_width || !p.block_height || o < 1 || o > 8) {
        throw Corrupt("Invalid TIFF block");
    }
    return p;
}

void write_page(TIFF *t, Stream &s, img::View v, uint32_t tile) {
    int n = img::channels(v.format());
    if (v.format() != Color::gray && v.format() != Color::rgb && v.format() != Color::rgba) {
        throw Unsupported("TIFF color conversion required");
    }
    auto set = [&](uint32_t tag, auto value) { s.check(TIFFSetField(t, tag, value)); };
    set(TIFFTAG_IMAGEWIDTH, v.cols());
    set(TIFFTAG_IMAGELENGTH, v.rows());
    set(TIFFTAG_SAMPLESPERPIXEL, n);
    set(TIFFTAG_BITSPERSAMPLE, static_cast<int>(tensor::width(v.dtype()) * 8));
    set(TIFFTAG_SAMPLEFORMAT, v.dtype() == Type::f32 ? SAMPLEFORMAT_IEEEFP : SAMPLEFORMAT_UINT);
    set(TIFFTAG_PLANARCONFIG, PLANARCONFIG_CONTIG);
    set(TIFFTAG_PHOTOMETRIC, n == 1 ? PHOTOMETRIC_MINISBLACK : PHOTOMETRIC_RGB);
    if (n == 4) {
        uint16_t extra = EXTRASAMPLE_UNASSALPHA;
        s.check(TIFFSetField(t, TIFFTAG_EXTRASAMPLES, 1, &extra));
    }
    auto pixel = n * tensor::width(v.dtype());
    if (!tile) {
        set(TIFFTAG_ROWSPERSTRIP, TIFFDefaultStripSize(t, 0));
        Bytes row(v.row(0).size());
        for (int y = 0; y < v.rows(); ++y) {
            s.limits.checkpoint();
            std::ranges::copy(v.row(y), row.begin());
            s.check(TIFFWriteScanline(t, row.data(), y, 0) == 1);
        }
    } else {
        set(TIFFTAG_TILEWIDTH, tile);
        set(TIFFTAG_TILELENGTH, tile);
        Bytes block(s.limits.check(uint64_t(tile) * tile, pixel, s.limits.decoded));
        for (uint64_t y = 0; y < unsigned(v.rows()); y += tile) {
            for (uint64_t x = 0; x < unsigned(v.cols()); x += tile) {
                s.limits.checkpoint();
                std::ranges::fill(block, std::byte{});
                auto count = std::min<uint64_t>(tile, v.cols() - x) * pixel;
                for (uint64_t j = 0; j < tile && y + j < unsigned(v.rows()); ++j) {
                    std::memcpy(block.data() + j * tile * pixel, v.row(y + j).data() + x * pixel,
                                count);
                }
                s.check(TIFFWriteTile(t, block.data(), x, y, 0, 0) >= 0);
            }
        }
    }
    s.check(TIFFWriteDirectory(t));
}

} // namespace

struct Tiff::State {
    Stream stream;
    Handle file;
    size_t count = 1;

    State(io::Reader r, Limits limits)
        : stream{r.window({r.tell(), r.remaining()}), limits, {}}, file(open(stream, "rm")) {
        limits.check(1, 1, limits.records);
        while (!TIFFLastDirectory(file.get())) {
            limits.check(++count, 1, limits.records);
            stream.check(TIFFReadDirectory(file.get()));
        }
    }
};

Tiff::Tiff(io::Reader source, Limits limits) : state_(std::make_unique<State>(source, limits)) {}

Tiff::~Tiff() = default;

size_t Tiff::pages() const {
    return state_->count;
}

Page Tiff::page(size_t index) {
    if (index >= pages()) {
        throw std::out_of_range("TIFF page");
    }
    auto t = state_->file.get();
    state_->stream.limits.checkpoint();
    if (TIFFCurrentDirectory(t) != index) {
        state_->stream.check(TIFFSetDirectory(t, index));
    }
    return describe(t);
}

Region Tiff::read(size_t index, Rect w, size_t scratch) {
    auto p = page(index);
    if (!w.width || !w.height || w.x >= p.width || w.y >= p.height || w.width > p.width - w.x ||
        w.height > p.height - w.y) {
        throw std::out_of_range("TIFF window");
    }
    auto t = state_->file.get();
    auto &s = state_->stream;
    auto n = img::channels(p.color);
    auto pixel = n * tensor::width(p.type);
    auto length = s.limits.check(uint64_t(p.block_width) * p.block_height, pixel,
                                 std::min<size_t>(scratch, PTRDIFF_MAX));
    tensor::Shape shape{w.height, w.width};
    if (n > 1) {
        shape.push_back(n);
    }
    Region out{tensor::Tensor(p.type, shape, s.limits.decoded), 0};
    Bytes block(length);
    auto dst = out.pixels.write().flat();
    // Use wide loop coordinates so a partial last tile at UINT32_MAX cannot wrap.
    for (uint64_t y = w.y - w.y % p.block_height; y < w.y + w.height; y += p.block_height) {
        for (uint64_t x = w.x - w.x % p.block_width; x < w.x + w.width; x += p.block_width) {
            s.limits.checkpoint();
            auto bytes =
                p.tiled
                    ? TIFFReadEncodedTile(t, TIFFComputeTile(t, x, y, 0, 0), block.data(), length)
                    : TIFFReadEncodedStrip(t, TIFFComputeStrip(t, y, 0), block.data(), length);
            s.check(bytes >= 0);
            ++out.blocks;
            auto left = std::max<uint64_t>(w.x, x);
            auto count = (std::min<uint64_t>(x + p.block_width, w.x + w.width) - left) * pixel;
            for (auto row = std::max<uint64_t>(y, w.y);
                 row < std::min<uint64_t>(y + p.block_height, w.y + w.height); ++row) {
                auto start = ((row - y) * p.block_width + left - x) * pixel;
                s.check(start + count <= uint64_t(bytes));
                std::memcpy(dst.data() + ((row - w.y) * w.width + left - w.x) * pixel,
                            block.data() + start, count);
            }
        }
    }
    return out;
}

Bytes encode_tiff(std::span<const img::View> pages, uint32_t tile, const Limits &limits, bool big) {
    if (pages.empty() || tile % 16) {
        throw std::invalid_argument("Invalid TIFF stack");
    }
    limits.check(pages.size(), 1, limits.records);
    Stream s{io::Reader(std::span<const std::byte>{}), limits, {}, 0, true};
    auto t = open(s, big ? "w8" : "w");
    for (auto v : pages) {
        write_page(t.get(), s, v, tile);
    }
    t.reset();
    s.check(true);
    return std::move(s.output);
}

} // namespace didpix::media
