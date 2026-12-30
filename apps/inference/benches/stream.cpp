#include "check.hpp"
#include <didpix/apps/inference/stream.hpp>

namespace didpix::apps::inference {
namespace {
void RecycleFrames(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    Stream queue(1, 2, 8, media::Overflow::wait);
    media::Frame frame{{42}, {img::DType::u8, {720, 1280, 3}, 1280 * 720 * 3}};
    const auto storage = frame.view().bytes().data();
    bench::measure(state, n, [&] {
        const auto first = queue.counts().received;
        for (size_t i = 0; i < n; ++i) {
            if (queue.offer(std::move(frame)).retry) {
                return false;
            }
            auto packet = queue.take();
            if (!packet || packet->key.ordinal != first + i) {
                return false;
            }
            frame = std::move(packet->frame);
        }
        return queue.counts().delivered == first + n && frame.view().bytes().data() == storage;
    });
}

BENCHMARK(RecycleFrames)->Arg(65536)->Arg(262144);
} // namespace
} // namespace didpix::apps::inference
