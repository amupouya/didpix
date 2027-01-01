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

namespace {
bool inside(const Page &p, Rect w) {
    return w.width && w.height && w.x < p.width && w.y < p.height && w.width <= p.width - w.x &&
           w.height <= p.height - w.y;
}

tensor::Shape shape(uint32_t h, uint32_t w, int channels) {
    tensor::Shape dims{h, w};
    if (channels > 1) {
        dims.push_back(channels);
    }
    return dims;
}

size_t block_size(const Page &p, const Limits &limits, size_t scratch) {
    return limits.check(uint64_t(p.block_width) * p.block_height,
                        img::channels(p.color) * tensor::width(p.type),
                        std::min<size_t>(scratch, PTRDIFF_MAX));
}

// Both the owning and borrowed paths use exactly the same codec reads.
// The last requested byte bounds every preceding row, including short strips.
template <class Emit>
size_t decode(TIFF *t, Stream &s, const Page &p, Rect w, Bytes &block, Emit emit) {
    const auto pixel = img::channels(p.color) * tensor::width(p.type);
    const auto directory = TIFFCurrentDirectory(t);
    size_t count = 0;
    for (uint64_t y = w.y - w.y % p.block_height; y < w.y + w.height; y += p.block_height) {
        for (uint64_t x = w.x - w.x % p.block_width; x < w.x + w.width; x += p.block_width) {
            s.limits.checkpoint();
            if (TIFFCurrentDirectory(t) != directory) {
                throw std::logic_error("TIFF page changed during iteration");
            }
            const auto bytes = p.tiled ? TIFFReadEncodedTile(t, TIFFComputeTile(t, x, y, 0, 0),
                                                             block.data(), block.size())
                                       : TIFFReadEncodedStrip(t, TIFFComputeStrip(t, y, 0),
                                                              block.data(), block.size());
            const auto left = std::max<uint64_t>(w.x, x), top = std::max<uint64_t>(w.y, y);
            const auto right = std::min<uint64_t>(x + p.block_width, w.x + w.width);
            const auto bottom = std::min<uint64_t>(y + p.block_height, w.y + w.height);
            const auto end = ((bottom - y - 1) * p.block_width + right - x) * pixel;
            s.check(bytes >= 0 && end <= uint64_t(bytes));
            emit(
                Rect{uint32_t(left), uint32_t(top), uint32_t(right - left), uint32_t(bottom - top)},
                uint32_t(left - x), uint32_t(top - y));
            ++count;
        }
    }
    return count;
}
} // namespace

Region Tiff::read(size_t index, Rect w, size_t scratch) {
    const auto p = page(index);
    if (!inside(p, w)) {
        throw std::out_of_range("TIFF window");
    }
    auto &s = state_->stream;
    const auto n = img::channels(p.color);
    const auto pixel = n * tensor::width(p.type);
    const auto length = block_size(p, s.limits, scratch);
    Region out{tensor::Tensor(p.type, shape(w.height, w.width, n), s.limits.decoded), 0};
    Bytes block(length);
    auto dst = out.pixels.write().flat();
    out.blocks = decode(state_->file.get(), s, p, w, block, [&](Rect r, size_t dx, size_t dy) {
        for (size_t i = 0; i < r.height; ++i) {
            const auto from = ((dy + i) * p.block_width + dx) * pixel;
            const auto to = ((r.y - w.y + i) * w.width + (r.x - w.x)) * pixel;
            std::memcpy(dst.data() + to, block.data() + from, r.width * pixel);
        }
    });
    return out;
}

size_t Tiff::visit(size_t index, Rect w, size_t max_blocks, size_t scratch,
                   const std::function<void(Rect, img::View)> &receive) {
    const auto p = page(index);
    if (!receive || !inside(p, w)) {
        throw std::invalid_argument("Invalid TIFF visit");
    }
    const size_t cols = (w.x + w.width - 1) / p.block_width - w.x / p.block_width + 1;
    const size_t rows = (w.y + w.height - 1) / p.block_height - w.y / p.block_height + 1;
    if (rows > max_blocks / cols) {
        throw std::length_error("TIFF block limit exceeded");
    }
    auto &s = state_->stream;
    const auto n = img::channels(p.color);
    Bytes block(block_size(p, s.limits, scratch));
    const img::View image({block, p.type, tensor::Layout(shape(p.block_height, p.block_width, n))},
                          p.color);
    const auto pixel = n * tensor::width(p.type);
    return decode(state_->file.get(), s, p, w, block, [&](Rect r, uint32_t dx, uint32_t dy) {
        s.limits.check(uint64_t(r.width) * r.height, pixel, s.limits.decoded);
        receive(r, image.roi(dx, dy, r.width, r.height));
    });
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
