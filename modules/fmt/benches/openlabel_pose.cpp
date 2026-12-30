#include "check.hpp"
#include <didpix/fmt/openlabel.hpp>

namespace didpix::fmt::openlabel {
namespace {
void ParseOpenLabelCuboids(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text =
        R"({"openlabel":{"metadata":{"schema_version":"1.0.0"},"objects":{"1":{"name":"car","type":"car","object_data":{"cuboid":[{"name":"e","val":[1,2,3,0,0,1.5707963267948966,4,5,6]}]}}}}})";
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto doc = read(reader);
            if (std::get<geo::Cuboid>(doc.evidence().data.at(0).geometry).center !=
                geo::Point3{1, 2, 3}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ParseOpenLabelCuboids)->Arg(512)->Arg(8192);
} // namespace
} // namespace didpix::fmt::openlabel
