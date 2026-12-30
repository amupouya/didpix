#include "check.hpp"
#include <didpix/media/cloud.hpp>

namespace didpix::media {
namespace {
void StreamLidarPly(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text = "ply\nformat ascii 1.0\nelement vertex " + std::to_string(n) +
                       "\nproperty double x\nproperty double y\nproperty double z\nproperty ushort "
                       "intensity\nend_header\n";
    for (unsigned i = 0; i < n; ++i) {
        text += "1.25 2 3 65535\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        size_t count = 0;
        bool valid = true;
        read_cloud(reader, 4096, [&](Points &&p) {
            valid &= p.first == count && p.fields.size() == 4;
            count += p.count;
        });
        return count == n && valid;
    });
}

BENCHMARK(StreamLidarPly)->Arg(65536)->Arg(262144);
} // namespace
} // namespace didpix::media
