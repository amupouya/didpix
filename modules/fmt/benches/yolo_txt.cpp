#include "check.hpp"
#include <didpix/fmt/yolo_txt.hpp>

namespace didpix::fmt::yolo_txt {
namespace {
void MapYoloBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text;
    for (unsigned i = 0; i < n; ++i) {
        text += "0 0.5 0.5 0.2 0.5\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    auto boxes = read(reader);
    bench::measure(state, n, [&] {
        auto out = pixels(boxes, {100, 80});
        return out.size() == n && out.back() == geo::XYXY{40, 20, 60, 60};
    });
}

BENCHMARK(MapYoloBoxes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::yolo_txt
