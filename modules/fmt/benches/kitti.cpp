#include "check.hpp"
#include <didpix/fmt/kitti.hpp>

namespace didpix::fmt::kitti {
namespace {
void ReadKittiBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text;
    for (unsigned i = 0; i < n; ++i) {
        text += "Car 0.25 1 0.15 3 4 200 60 2 3 5 1 2 9 -1.57 4.75\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto d = read(reader, {Mode::object, 7});
        return d.rows.size() == n && d.rows.back().pixels == geo::XYXY{3, 4, 200, 60};
    });
}

BENCHMARK(ReadKittiBoxes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::kitti
