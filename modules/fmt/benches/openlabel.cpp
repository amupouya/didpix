#include "check.hpp"
#include <didpix/fmt/openlabel.hpp>

namespace didpix::fmt::openlabel {
namespace {
void ReadOpenLabelObjects(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text = R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},"objects":{)";
    for (unsigned i = 0; i < n; ++i) {
        if (i) {
            text += ",";
        }
        text += "\"" + std::to_string(i) + R"(":{"name":"car","type":"car"})";
    }
    text += "}}}";
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto doc = read(reader);
        return doc.evidence().elements.size() == n;
    });
}

BENCHMARK(ReadOpenLabelObjects)->Arg(512)->Arg(8192);
} // namespace
} // namespace didpix::fmt::openlabel
