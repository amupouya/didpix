#include "check.hpp"
#include <didpix/fmt/coco.hpp>
#include <algorithm>

namespace didpix::fmt::coco {
namespace {
void DecodePanopticRgb(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Segment segments[] = {{1, 5, n * n, {0, 0, double(n), double(n)}, false}};
    std::vector<uint8_t> rgb(3 * n);
    for (size_t i = 0; i < rgb.size(); i += 3) {
        rgb[i] = 1;
    }
    bench::measure(state, n * n, [&] {
        auto masks =
            decode({n, n}, segments, [&](auto, auto row) { std::ranges::copy(rgb, row.begin()); });
        return masks.size() == 1 && masks[0].spans().size() == n;
    });
}

void ScanTable(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    std::string text = "[";
    for (size_t i = 0; i < n; ++i) {
        if (i) {
            text += ',';
        }
        text += R"({"category_id":7,"image_id":)" + std::to_string(i % 2) +
                R"(,"bbox":[1,2,3,4],"score":0.5})";
    }
    text += ']';
    Catalog catalog{{1, 1}, {{0, {8, 8}}, {1, {8, 8}}}, {{7}}};
    Document doc(io::Reader(std::as_bytes(std::span(text))), {2, 1}, Task::boxes, &catalog);
    bench::measure(state, n, [&] {
        size_t seen = 0;
        doc.scan_table(Table::annotations, 256, [&](auto items) {
            for (auto &item : items) {
                auto &a = std::get<Annotation>(item.record);
                if (item.row != seen || a.image != seen % 2 || a.box->w != 3) {
                    throw std::logic_error("Incorrect COCO row");
                }
                ++seen;
            }
        });
        return seen == n;
    });
}

BENCHMARK(ScanTable)->Arg(4096)->Arg(131072);

BENCHMARK(DecodePanopticRgb)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::fmt::coco
