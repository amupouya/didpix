#include "check.hpp"
#include <didpix/fmt/yolo.hpp>

namespace didpix::fmt::yolo {
namespace {
void ReadYoloVocabulary(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text = "path: .\ntrain: images/train\nval: images/val\nnames:\n";
    for (unsigned i = 0; i < n; ++i) {
        text += "  " + std::to_string(i) + ": class" + std::to_string(i) + "\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto result = read(reader);
        return result.count == n && result.names[0] == "class0";
    });
}

BENCHMARK(ReadYoloVocabulary)->Arg(512)->Arg(8192);
} // namespace
} // namespace didpix::fmt::yolo
