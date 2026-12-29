#include <didpix/media/video.hpp>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
}

namespace didpix::media {

namespace {

struct Encoder {
    Limits limits;
    Bytes output;
    std::exception_ptr failure;
    AVFormatContext *container = nullptr;
    AVCodecContext *codec = nullptr;
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    AVIOContext *io = nullptr;
    AVStream *stream = nullptr;

    explicit Encoder(Limits bounds) : limits(bounds) {}

    ~Encoder() {
        av_frame_free(&frame);
        av_packet_free(&packet);
        avcodec_free_context(&codec);
        avformat_free_context(container);
        if (io) {
            av_freep(&io->buffer);
            avio_context_free(&io);
        }
    }

    static int write(void *opaque, const uint8_t *p, int n) noexcept {
        auto &self = *static_cast<Encoder *>(opaque);
        try {
            self.limits.check(n, 1, self.limits.encoded - self.output.size());
            auto bytes = reinterpret_cast<const std::byte *>(p);
            self.output.insert(self.output.end(), bytes, bytes + n);
            return n;
        } catch (...) {
            self.failure = std::current_exception();
            return AVERROR(EIO);
        }
    }

    void check(int code) const {
        if (failure) {
            std::rethrow_exception(failure);
        }
        if (code < 0) {
            throw Corrupt("FFV1 output failed");
        }
    }

    void start(int w, int h) {
        limits.check(uint64_t(w) * h, 4, limits.decoded);
        auto encoder = avcodec_find_encoder(AV_CODEC_ID_FFV1);
        if (!encoder) {
            throw Unsupported("FFV1 unavailable");
        }
        check(avformat_alloc_output_context2(&container, nullptr, "matroska", nullptr));
        codec = avcodec_alloc_context3(encoder);
        stream = avformat_new_stream(container, nullptr);
        if (!frame || !packet || !codec || !stream) {
            throw std::bad_alloc();
        }
        codec->width = w;
        codec->height = h;
        codec->time_base = {1, 1000};
        codec->pix_fmt = AV_PIX_FMT_BGR0;
        codec->thread_count = 1;
        if (container->oformat->flags & AVFMT_GLOBALHEADER) {
            codec->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
        }
        check(avcodec_open2(codec, encoder, nullptr));
        check(avcodec_parameters_from_context(stream->codecpar, codec));
        stream->time_base = codec->time_base;
        auto p = static_cast<uint8_t *>(av_malloc(32768));
        if (!p) {
            throw std::bad_alloc();
        }
        io = avio_alloc_context(p, 32768, 1, this, nullptr, write, nullptr);
        if (!io) {
            av_free(p);
            throw std::bad_alloc();
        }
        container->pb = io;
        check(avformat_write_header(container, nullptr));
        frame->format = codec->pix_fmt;
        frame->width = w;
        frame->height = h;
        check(av_frame_get_buffer(frame, 32));
    }

    void send(AVFrame *input) {
        check(avcodec_send_frame(codec, input));
        for (;;) {
            int code = avcodec_receive_packet(codec, packet);
            if (code == AVERROR(EAGAIN) || code == AVERROR_EOF) {
                return;
            }
            check(code);
            av_packet_rescale_ts(packet, codec->time_base, stream->time_base);
            packet->stream_index = stream->index;
            check(av_interleaved_write_frame(container, packet));
        }
    }

    void add(const VideoSample &sample) {
        limits.checkpoint();
        auto v = sample.pixels;
        if (v.cols() != codec->width || v.rows() != codec->height ||
            v.dtype() != tensor::DType::u8 || v.format() != img::Format::rgb) {
            throw Unsupported("Expected matching RGB8 frames");
        }
        check(av_frame_make_writable(frame));
        for (int y = 0; y < v.rows(); ++y) {
            auto src = reinterpret_cast<const uint8_t *>(v.row(y).data());
            auto dest = frame->data[0] + size_t(y) * frame->linesize[0];
            for (int x = 0; x < v.cols(); ++x, src += 3, dest += 4) {
                dest[0] = src[2];
                dest[1] = src[1];
                dest[2] = src[0];
                dest[3] = 0;
            }
        }
        frame->pts = sample.pts_ms;
        send(frame);
    }
};

} // namespace

Bytes encode_video(std::span<const VideoSample> frames, const Limits &limits) {
    limits.check(frames.size(), 1, limits.records);
    if (frames.empty()) {
        throw std::invalid_argument("Empty clip");
    }
    Encoder e(limits);
    e.start(frames.front().pixels.cols(), frames.front().pixels.rows());
    int64_t last = -1;
    for (auto &sample : frames) {
        if (sample.pts_ms <= last) {
            throw std::invalid_argument("Expected increasing timestamps");
        }
        last = sample.pts_ms;
        e.add(sample);
    }
    e.send(nullptr);

    // The encoder may delay packets. Finish draining them before closing the container and
    // flushing its byte stream.
    e.check(av_write_trailer(e.container));
    avio_flush(e.io);
    e.check(e.io->error);
    return std::move(e.output);
}

} // namespace didpix::media
