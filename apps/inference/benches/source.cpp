#include "check.hpp"
#include <didpix/apps/inference/source.hpp>
#include "../tests/fixture.hpp"

namespace didpix::apps::inference {
namespace {
void ReadFrames(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const auto encoded = media::encode_image(test::pixels());
    std::vector<Key> keys;
    std::vector<size_t> order;
    for (size_t i = 0; i < n; ++i) {
        keys.push_back({i + 1, 1, i});
        order.push_back(i);
    }
    media::OpenFrame open = [&](size_t i) -> media::OpenFrame::result_type {
        if (i % 8 == 0) {
            return {};
        }
        return media::OpenFrame::result_type(std::in_place, std::span(encoded));
    };
    bench::measure(state, n, [&] {
        size_t seen = 0, ready = 0;
        bool valid = true;
        images(keys, order, open, [&](const Frame &f) {
            valid &=
                f.key.ordinal == seen && (f.state == media::FrameState::ready) == (seen % 8 != 0);
            ready += f.pixels.has_value();
            ++seen;
        });
        return valid && seen == n && ready == n - n / 8;
    });
}

BENCHMARK(ReadFrames)->Arg(4096)->Arg(32768);
} // namespace
} // namespace didpix::apps::inference
