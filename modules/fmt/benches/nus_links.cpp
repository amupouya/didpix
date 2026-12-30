#include "check.hpp"
#include <didpix/fmt/nus.hpp>

namespace didpix::fmt::nus {
namespace {
void ResolveAttributeTokens(benchmark::State &state) {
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
    Dataset d({2, 9}, input);
    std::vector<std::string> tokens;
    for (unsigned i = 0; i < n; ++i) {
        tokens.push_back(std::to_string(i));
    }
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            if (d.find(Kind::attribute, tokens[i]) != i) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveAttributeTokens)->Arg(4096)->Arg(32768);
} // namespace
} // namespace didpix::fmt::nus
