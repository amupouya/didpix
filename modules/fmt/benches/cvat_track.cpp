#include "check.hpp"
#include <didpix/fmt/cvat.hpp>

namespace didpix::fmt::cvat {
namespace {
void FindTrackObservations(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text =
        R"(<annotations><version>1.1</version><meta><task><id>11</id><mode>interpolation</mode><original_size><width>120</width><height>90</height></original_size></task></meta><track id="0" label="car">)";
    for (unsigned i = 0; i < n; ++i) {
        text += R"(<box frame=")" + std::to_string(i) +
                R"(" xtl="4" ytl="7" xbr="12" ybr="13" outside="0" occluded="0" keyframe="1"/>)";
    }
    text += "</track></annotations>";
    io::Reader reader(std::as_bytes(std::span(text)));
    auto d = read(reader);
    auto &track = std::get<Track>(d.records.at(0));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            if (lookup(track, i).state != State::observation) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(FindTrackObservations)->Arg(4096)->Arg(32768);
} // namespace
} // namespace didpix::fmt::cvat
