#include "check.hpp"
#include <didpix/media/mesh.hpp>

namespace didpix::media {
namespace {
void LoadObjFaces(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text = "o roof\nv 1 0 0\nv 0 2 0\nv 0 0 3\n";
    for (unsigned i = 0; i < n; ++i) {
        text += "f 1 2 3\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto mesh = read_mesh(reader, Format::obj);
        return mesh.size() == 1 && mesh.front().faces.size() == n &&
               mesh.front().vertices[2].z == 3;
    });
}

BENCHMARK(LoadObjFaces)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::media
