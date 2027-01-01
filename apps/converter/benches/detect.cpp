#include "check.hpp"
#include <didpix/apps/converter/detect.hpp>
#include "dataset.hpp"

namespace didpix::apps::converter {
namespace {
void PrepareCocoBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(1, n);
    Source src(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping map({3, 1}, {11, 91});
    auto request = workload::request(1);
    bench::measure(state, n, [&] {
        auto out = detect(src, map, request);
        return out.boxes().size() == n && out.boxes().back() == geo::XYXY{40, 20, 60, 60};
    });
}

void PrepareSelection(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    constexpr unsigned count = 8;
    auto text = workload::instances(n, count);
    Source source(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping mapping({3, 1}, {11, 91});
    bench::measure(state, n * count, [&] {
        size_t seen = 0;
        auto request = [](const auto &image) { return workload::request(image.id); };
        detect_all(source, mapping, request, [&](Detection d) {
            if (d.identity().request.image.id != ++seen || d.boxes().size() != count ||
                d.identity().rows.back().object.id != seen * count ||
                d.boxes().back() != geo::XYXY{40, 20, 60, 60}) {
                throw std::logic_error("Wrong COCO selection");
            }
        });
        return seen == n;
    });
}

BENCHMARK(PrepareSelection)->Arg(1024)->Arg(16384);
BENCHMARK(PrepareCocoBoxes)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::converter
