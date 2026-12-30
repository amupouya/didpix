#include "check.hpp"
#include <didpix/apps/inspector/files.hpp>
#include "onnx_fixture.hpp"
#include <array>

namespace didpix::apps::inspector {
namespace {
void CheckSidecars(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const Artifact model{io::Reader(io::File(bench::onnx_path("external.onnx")))};
    const std::array<std::byte, 12> content{};
    model::Files resources;
    resources.try_emplace("w.bin", io::Reader(content));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto inventory = files(model, resources);
            const auto &file = inventory.resources.at("w.bin");
            if (!inventory.complete() || file.required != 12 || file.entries.size() != 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(CheckSidecars)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::inspector
