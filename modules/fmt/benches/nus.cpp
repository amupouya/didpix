#include "check.hpp"
#include <didpix/fmt/nus.hpp>

namespace didpix::fmt::nus {
namespace {
void ReadNuScenesAttributes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string json = "[";
    for (unsigned i = 0; i < n; ++i) {
        if (i) {
            json += ",";
        }
        json += R"({"token":")" + std::to_string(i) + R"(","name":"same"})";
    }
    json += "]";
    std::array input{Table{Kind::attribute, {1, 1}, io::Reader(std::as_bytes(std::span(json)))}};
    bench::measure(state, n, [&] {
        Dataset d({2, 9}, input);
        return d.rows().size() == n && d.find(Kind::attribute, "0") == 0;
    });
}

BENCHMARK(ReadNuScenesAttributes)->Arg(4096)->Arg(32768);
} // namespace
} // namespace didpix::fmt::nus
