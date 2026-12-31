#include "data.hpp"

namespace {
void CompareMillionValues(::benchmark::State &state) {
    using namespace didpix::tensor;
    std::vector<float> a(1 << 20, 1), b = a;
    b.back() = 2;
    auto view = [](auto &v) {
        return View(std::as_bytes(std::span(v)), DType::f32, Layout({v.size()}));
    };
    auto x = view(a), y = view(b);
    bm::Sample s{1, 1, {a.size()}};
    didpix::bench::measure(state, 1048576, [&] {
        auto c = bm::parity("reference");
        bm::check(c, s, s, x, y);
        return c.mismatches == 1 && c.elements == a.size();
    });
}

BENCHMARK(CompareMillionValues);
} // namespace
