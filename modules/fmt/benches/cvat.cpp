#include "check.hpp"
#include <didpix/fmt/cvat.hpp>

namespace didpix::fmt::cvat {
namespace {
void ParseImageAnnotations(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text =
        R"(<annotations><version>1.1</version><meta><task><id>8</id><mode>annotation</mode></task></meta>)";
    for (unsigned i = 0; i < n; ++i) {
        text +=
            R"(<image id=")" + std::to_string(i) +
            R"(" name="a.png" width="12" height="8"><box label="person" xtl="1" ytl="0" xbr="4" ybr="5"/></image>)";
    }
    text += "</annotations>";
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto d = read(reader);
        return d.records.size() == n && std::get<Image>(d.records.back()).shapes.size() == 1;
    });
}

BENCHMARK(ParseImageAnnotations)->Arg(512)->Arg(8192);
} // namespace
} // namespace didpix::fmt::cvat
