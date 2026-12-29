#include <didpix/media/video.hpp>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libavutil/pixdesc.h>
}
#include <system_error>
#include <limits>

namespace didpix::media {

namespace {

using Steady = std::chrono::steady_clock;

std::optional<int64_t> timestamp(int64_t value) {
    if (value == AV_NOPTS_VALUE) {
        return {};
    }
    return value;
}

// JPEG-range formats have the same plane layout as their YUV counterparts.
// Pass range separately so the scaler can reuse its cached conversion context.
AVPixelFormat planar(AVPixelFormat f) {
    switch (f) {
    case AV_PIX_FMT_YUVJ420P:
        return AV_PIX_FMT_YUV420P;
    case AV_PIX_FMT_YUVJ422P:
        return AV_PIX_FMT_YUV422P;
    case AV_PIX_FMT_YUVJ444P:
        return AV_PIX_FMT_YUV444P;
    case AV_PIX_FMT_YUVJ440P:
        return AV_PIX_FMT_YUV440P;
    case AV_PIX_FMT_YUVJ411P:
        return AV_PIX_FMT_YUV411P;
    default:
        return f;
    }
}

int coefficients(AVColorSpace space) {
    switch (space) {
    case AVCOL_SPC_BT709:
        return SWS_CS_ITU709;
    case AVCOL_SPC_BT2020_NCL:
        return SWS_CS_BT2020;
    case AVCOL_SPC_SMPTE240M:
        return SWS_CS_SMPTE240M;
    case AVCOL_SPC_FCC:
        return SWS_CS_FCC;
    default:
        return SWS_CS_DEFAULT;
    }
}

int deny_external(AVFormatContext *, AVIOContext **, const char *, int, AVDictionary **) {
    return AVERROR(EPERM);
}

} // namespace

struct Video::State {
    Limits limits;
    std::optional<io::Reader> reader;
    std::chrono::milliseconds timeout{};
    Steady::time_point deadline = Steady::time_point::max();
    AVFormatContext *input = nullptr;
    AVIOContext *io = nullptr;
    AVStream *stream = nullptr;
    AVCodecContext *decoder = nullptr;
    SwsContext *conversion = nullptr;
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    std::exception_ptr failure;
    bool draining = false;

    explicit State(Limits bounds) : limits(bounds) {}

    ~State() {
        av_frame_free(&frame);
        av_packet_free(&packet);
        sws_freeContext(conversion);
        avcodec_free_context(&decoder);
        avformat_close_input(&input);
        if (io) {
            av_freep(&io->buffer);
            avio_context_free(&io);
        }
    }

    void begin() {
        limits.checkpoint();
        if (timeout.count()) {
            deadline = Steady::now() + timeout;
        }
    }

    static int interrupt(void *p) {
        auto &s = *static_cast<State *>(p);
        return s.limits.stop.stop_requested() || Steady::now() >= s.deadline;
    }

    void check(int code) const {
        if (failure) {
            std::rethrow_exception(failure);
        }
        limits.checkpoint();
        if (Steady::now() >= deadline) {
            throw std::system_error(std::make_error_code(std::errc::timed_out));
        }
        if (code < 0) {
            char text[AV_ERROR_MAX_STRING_SIZE]{};
            av_strerror(code, text, sizeof text);
            throw Corrupt(text);
        }
    }

    static int read(void *p, uint8_t *dst, int n) noexcept {
        auto &s = *static_cast<State *>(p);
        try {
            auto got =
                s.reader->read({reinterpret_cast<std::byte *>(dst), size_t(n)}, s.limits.stop);
            return got ? static_cast<int>(got) : AVERROR_EOF;
        } catch (...) {
            s.failure = std::current_exception();
            return AVERROR(EIO);
        }
    }

    static int64_t seek_bytes(void *p, int64_t offset, int flags) noexcept {
        auto &s = *static_cast<State *>(p);
        auto &r = *s.reader;
        if (flags & AVSEEK_SIZE) {
            return r.size();
        }
        int mode = flags & ~AVSEEK_FORCE;
        try {
            if (mode == SEEK_SET) {
                r.seek(offset, io::Origin::begin);
            } else if (mode == SEEK_CUR) {
                r.seek(offset, io::Origin::current);
            } else if (mode == SEEK_END) {
                r.seek(offset, io::Origin::end);
            } else {
                return AVERROR(EINVAL);
            }
            return r.tell();
        } catch (...) {
            return AVERROR(EINVAL);
        }
    }

    void attach() {
        if (reader->size() > INT64_MAX) {
            throw std::length_error("Video extent");
        }
        constexpr int size = 32768;
        auto buffer = static_cast<uint8_t *>(av_malloc(size));
        if (!buffer) {
            throw std::bad_alloc();
        }
        io = avio_alloc_context(buffer, size, 0, this, read, nullptr, seek_bytes);
        if (!io) {
            av_free(buffer);
            throw std::bad_alloc();
        }
        input->pb = io;
        input->flags |= AVFMT_FLAG_CUSTOM_IO;
        // A local container must not follow URLs or open sidecar files on its own.
        input->io_open = deny_external;
    }

    void open(const char *name, const AVInputFormat *format, int requested) {
        begin();
        input = avformat_alloc_context();
        if (!input || !packet || !frame) {
            throw std::bad_alloc();
        }
        input->interrupt_callback = {interrupt, this};
        input->probesize = std::min<std::size_t>(limits.header, INT64_MAX);
        if (reader) {
            attach();
        }
        check(avformat_open_input(&input, name, format, nullptr));
        check(avformat_find_stream_info(input, nullptr));
        const AVCodec *codec = nullptr;
        int id = av_find_best_stream(input, AVMEDIA_TYPE_VIDEO, requested, -1, &codec, 0);
        if (id < 0 || !codec) {
            throw Unsupported("No decodable video stream");
        }
        stream = input->streams[id];
        decoder = avcodec_alloc_context3(codec);
        if (!decoder) {
            throw std::bad_alloc();
        }
        check(avcodec_parameters_to_context(decoder, stream->codecpar));
        decoder->pkt_timebase = stream->time_base;
        decoder->max_pixels = std::min<size_t>(limits.decoded / 3, INT64_MAX);
        decoder->thread_count = 1;
        decoder->err_recognition = AV_EF_EXPLODE;
        check(avcodec_open2(decoder, codec, nullptr));
    }

    bool decode() {
        begin();
        for (;;) {
            check(0);
            int status = avcodec_receive_frame(decoder, frame);
            if (status == 0) {
                if (frame->flags & AV_FRAME_FLAG_CORRUPT) {
                    throw Corrupt("Corrupt video frame");
                }
                return true;
            }
            if (status == AVERROR_EOF) {
                return false;
            }
            if (status != AVERROR(EAGAIN)) {
                check(status);
            }
            if (draining) {
                throw Corrupt("Decoder requested input after drain");
            }
            for (;;) {
                status = av_read_frame(input, packet);
                if (status == AVERROR_EOF) {
                    check(input->pb ? input->pb->error : 0);
                    check(avcodec_send_packet(decoder, nullptr));
                    draining = true;
                    break;
                }
                check(status);
                if (packet->stream_index == stream->index) {
                    auto result = avcodec_send_packet(decoder, packet);
                    av_packet_unref(packet);
                    check(result);
                    break;
                }
                av_packet_unref(packet);
            }
        }
    }

    Stamp stamp() const {
        return {timestamp(frame->best_effort_timestamp),
                frame->duration > 0 ? std::optional<int64_t>(frame->duration) : std::nullopt,
                bool(frame->flags & AV_FRAME_FLAG_KEY)};
    }

    Frame rgb() {
        int w = frame->width, h = frame->height;
        if (w <= 0 || h <= 0 || w > INT_MAX / 3) {
            throw Corrupt("Video dimensions");
        }
        limits.check(uint64_t(w) * h, 3, limits.decoded);
        auto format = AVPixelFormat(frame->format);
        auto planes = planar(format);
        conversion = sws_getCachedContext(conversion, w, h, planes, w, h, AV_PIX_FMT_RGB24,
                                          SWS_BILINEAR, nullptr, nullptr, nullptr);
        if (!conversion) {
            throw Unsupported("Video pixel format");
        }
        auto desc = av_pix_fmt_desc_get(planes);
        if (desc && !(desc->flags & AV_PIX_FMT_FLAG_RGB) && desc->nb_components >= 3) {
            auto table = sws_getCoefficients(coefficients(frame->colorspace));
            bool full = format != planes || frame->color_range == AVCOL_RANGE_JPEG;
            check(sws_setColorspaceDetails(conversion, table, full, table, 1, 0, 1 << 16, 1 << 16));
        }
        tensor::Tensor pixels(tensor::DType::u8, {size_t(h), size_t(w), 3}, limits.decoded);
        uint8_t *out[]{reinterpret_cast<uint8_t *>(pixels.write().flat().data()), nullptr, nullptr,
                       nullptr};
        int strides[]{w * 3, 0, 0, 0};
        if (sws_scale(conversion, frame->data, frame->linesize, 0, h, out, strides) != h) {
            throw Corrupt("Video conversion");
        }
        limits.checkpoint();
        return {stamp(), std::move(pixels)};
    }
};

Video::Video(io::Reader source, Limits limits, std::optional<int> stream)
    : state_(std::make_unique<State>(limits)) {
    if (stream && *stream < 0) {
        throw std::invalid_argument("Negative stream index");
    }
    state_->reader = source.window({source.tell(), source.remaining()});
    state_->open(nullptr, nullptr, stream.value_or(-1));
}

Video::Video(std::string source, std::string driver, Limits limits,
             std::chrono::milliseconds timeout)
    : state_(std::make_unique<State>(limits)) {
    state_->timeout = timeout;
    auto input = av_find_input_format(driver.c_str());
    if (!input) {
        throw Unsupported("Unavailable input driver");
    }
    state_->open(source.c_str(), input, -1);
}

Video::~Video() = default;

VideoInfo Video::info() const {
    auto s = state_->stream;
    return {s->index,
            s->codecpar->width,
            s->codecpar->height,
            scene::Clock(s->time_base.num, s->time_base.den),
            timestamp(s->start_time),
            timestamp(s->duration),
            avcodec_get_name(s->codecpar->codec_id)};
}

std::optional<Frame> Video::next() {
    if (!state_->decode()) {
        return {};
    }
    return state_->rgb();
}

std::optional<Frame> Video::seek(int64_t target) {
    auto &s = *state_;
    s.begin();
    s.check(av_seek_frame(s.input, s.stream->index, target, AVSEEK_FLAG_BACKWARD));
    avcodec_flush_buffers(s.decoder);
    s.draining = false;
    while (s.decode()) {
        auto pts = s.stamp().pts;
        if (!pts) {
            throw Unsupported("Missing PTS during seek");
        }
        if (*pts >= target) {
            return s.rgb();
        }
    }
    return {};
}

Timeline Video::index() {
    std::vector<Stamp> stamps;
    auto &s = *state_;
    while (s.decode()) {
        s.limits.check(stamps.size() + 1, 1, s.limits.records);
        s.limits.check(stamps.size() + 1, sizeof(Stamp) * 2 + sizeof(SeekPoint), s.limits.decoded);
        stamps.push_back(s.stamp());
    }
    return Timeline(info().clock, stamps, s.limits);
}

} // namespace didpix::media
