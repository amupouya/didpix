#include "check.hpp"
#include <didpix/fmt/sidecar.hpp>

namespace didpix::fmt::sidecar {
namespace {
void VerifyIdentityRows(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const ExportKey key{
        {"yolo", "1", "txt", "image", "detect"}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, "edges"};
    std::vector<Row> rows;
    rows.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        rows.push_back({{i + 1, 1}, 91, 91, 1});
    }
    const View view{key, {{1, 2}, 3}, 4, "a.txt", "sample.jpg", 1920, 1080, {}, {}, rows};
    std::vector<std::byte> bytes;
    write(view, [&](auto part) { bytes.insert(bytes.end(), part.begin(), part.end()); });
    bench::measure(state, n, [&] { return matches(view, io::Reader(bytes)); });
}

void VerifyManifest(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const ExportKey key{
        {"yolo", "1", "txt", "image", "detect"}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, "edges"};
    const auto entry = [&](size_t i) {
        return View{key, {{1, i}, 3}, i, "a.txt", "sample.jpg", 1920, 1080, {}, {}, {}};
    };
    std::vector<std::byte> bytes;
    write_manifest(n, entry,
                   [&](auto part) { bytes.insert(bytes.end(), part.begin(), part.end()); });
    bench::measure(state, n, [&] { return matches_manifest(n, entry, io::Reader(bytes)); });
}

BENCHMARK(VerifyManifest)->Arg(4096)->Arg(65536);
BENCHMARK(VerifyIdentityRows)->Arg(4096)->Arg(131072);
} // namespace
} // namespace didpix::fmt::sidecar
