#include "detector.hpp"
#include <iostream>

namespace {
using namespace didpix;
using namespace didpix::test;

/// Only metadata and counters leave this function. Frames stay in memory.
void check(media::Feed feed) {
    Detector cpu(model::onnx_cpu().value());
#ifdef DIDPIX_TEST_CUDA
    Detector second(model::onnx_cuda({.arena_bytes = 128u << 20}).value());
    if (!second.session.identity().cuda) {
        throw std::runtime_error("Missing CUDA provider");
    }
#else
    Detector second(model::onnx_cpu().value());
#endif
    media::Live input(feed);
    auto info = input.info();
    app::Stream queue(1, 1, 2, media::Overflow::drop_oldest);
    constexpr size_t frames = 5;
    for (size_t i = 0; i < frames; ++i) {
        auto frame = input.next();
        if (!frame) {
            throw std::runtime_error("Unexpected end of stream");
        }
        auto status = queue.offer(std::move(*frame));
        if (status.retry || status.dropped.has_value() != (i >= 2) ||
            (i >= 2 && status.dropped->ordinal != i - 2)) {
            throw std::runtime_error("Wrong live drop identity");
        }
    }
    input.stop();
    if (input.backlog().dropped) {
        throw std::runtime_error("Unexpected upstream loss");
    }
    while (auto packet = queue.take()) {
        auto view = packet->frame.view();
        if (view.cols() != info.width || view.rows() != info.height) {
            throw std::runtime_error("Changed live frame dimensions");
        }
        std::array jobs{app::Job{packet->key, view}};
        const auto pair =
            app::paired(second.worker, cpu.worker, jobs, {}, {}, {}, {.capture = true});
        const auto &region = pair.actual.predictions.at(0).regions.at(0);
        if (pair.comparison.first_observed || !pair.comparison.raw ||
            pair.comparison.raw->count != 6 || region.bounds.x1 != 0 || region.bounds.y1 != 0 ||
            region.bounds.x2 != info.width || region.bounds.y2 != info.height ||
            region.score.label != 7) {
            throw std::runtime_error("Invalid live prediction or parity failure");
        }
        if (feed.kind == media::SourceKind::rtsp && region.score.value < .93) {
            throw std::runtime_error("Expected the red RTSP reference pattern");
        }
    }
    auto counts = queue.counts();
    if (counts.received != frames || counts.delivered != 2 || counts.dropped != 3 ||
        counts.pending) {
        throw std::runtime_error("Unbalanced live counters");
    }
    std::cout << info.width << 'x' << info.height << " " << info.codec << " CPU vs "
              << second.session.identity().device
              << ", 5 received, 3 drops verified, 2 paired predictions passed\n";
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 3) {
        return 2;
    }
    const std::string_view mode = argv[1];
    try {
        using namespace didpix::media;
        if (mode == "--camera") {
            check({SourceKind::camera, argv[2], 1, Overflow::wait});
        } else if (mode == "--rtsp-red") {
            check({SourceKind::rtsp, argv[2], 1, Overflow::wait});
        } else {
            return 2;
        }
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
