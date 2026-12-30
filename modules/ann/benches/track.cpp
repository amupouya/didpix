#include "check.hpp"
#include <didpix/ann/track.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/boxes.hpp>

namespace didpix::ann {
namespace {
void InterpolateKeyframes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto key = [](scene::Time time, double x) {
        return Keyframe{{0, time},
                        time,
                        std::make_shared<const Attachment>(
                            Attachment{1, {5, 1}, 2, {1}, geo::XYXY{x, 0, x + 1, 1}}),
                        Visibility::visible,
                        false,
                        false};
    };
    Track track(2, 5, {key(0, 0), key(40, 8)});
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto r = track.sample({0, 10}, 40);
            if (!r.geometry || std::get<geo::XYXY>(*r.geometry).x1 != 2) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(InterpolateKeyframes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann
