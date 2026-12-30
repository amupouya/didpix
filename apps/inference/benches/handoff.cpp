#include "check.hpp"
#include <didpix/apps/inference/handoff.hpp>
#include "sequence.hpp"

#include <array>

namespace didpix::apps::inference {
namespace {
void HandOffFrames(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    auto batch = fixture::sequence(n);
    std::vector<Pin> pins;
    for (auto key : batch.keys) {
        pins.push_back({key, {1, 2, 3, 4, 5, 6, 7, 8}, "model"});
    }
    const Evidence evidence(std::move(batch), std::move(pins));
    const ann::Rejections rejected({});
    bench::measure(state, n, [&] {
        for (size_t i = 0; i < n; ++i) {
            const std::array ids{Payload{0, i + 1, i + 9}};
            const auto delivered = handoff(evidence, i, evidence.pin(i), ids, rejected);
            if (delivered.items.size() != 1 ||
                delivered.items.front().proposal.state() != ann::Disposition::suggested) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(HandOffFrames)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::inference
