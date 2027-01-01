#include <didpix/media/tiff.hpp>
#include "check.hpp"
#include <didpix/apps/doctor/files.hpp>
#include "png.hpp"

namespace didpix::apps::doctor {
namespace {
void CheckPng(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::Png png(n);
    auto source = png.reader(state.range(1));
    Asset rows[]{{{{1, 1}, 2}, 0, media::Format::png, data::Extent{n, n}}};
    media::OpenFrame open = [&](size_t) { return std::optional{source}; };
    bench::measure(state, n * n, [&] {
        Report report({1, 1});
        files(report, rows, open);
        return report.findings().empty();
    });
}

void CheckTiff(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    tensor::Tensor pixels(tensor::DType::u8, {n, n}, n * n);
    const img::View image(pixels.read(), img::Format::gray);
    auto bytes = media::encode_tiff({&image, 1}, 128);
    Asset rows[]{{{{1, 1}, 2}, 0, media::Format::tiff, data::Extent{n, n}}};
    bench::measure(state, n * n, [&] {
        Report report({1, 1});
        files(report, rows, [&](size_t) { return std::optional{io::Reader(bytes)}; });
        return report.findings().empty();
    });
}

BENCHMARK(CheckTiff)->Arg(2048)->Arg(4096);

BENCHMARK(CheckPng)->ArgsProduct({{32, 512}, {0, 1}});
} // namespace
} // namespace didpix::apps::doctor
