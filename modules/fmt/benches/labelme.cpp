#include "check.hpp"
#include <didpix/fmt/labelme.hpp>

namespace didpix::fmt::labelme {
namespace {
void ParseLabelMeShapes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text =
        R"({"version":"5.8.1","imagePath":"img.png","imageData":null,"imageWidth":40,"imageHeight":20,"shapes":[)";
    for (unsigned i = 0; i < n; ++i) {
        if (i) {
            text += ",";
        }
        text += R"({"label":"car","shape_type":"rectangle","points":[[12,9],[1,2]]})";
    }
    text += "]}";
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto doc = read(reader);
        return doc.shapes.size() == n;
    });
}

BENCHMARK(ParseLabelMeShapes)->Arg(512)->Arg(8192);
} // namespace
} // namespace didpix::fmt::labelme
