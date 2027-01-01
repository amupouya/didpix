/// One untimed or timed pass per process. The caller alternates two builds.
/// Only provider calls are timed. Check all outputs before accepting a pass.
#include <didpix/tensor/compare.hpp>
#include <didpix/tensor/copy.hpp>
#include <didpix/tensor/quant.hpp>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
using namespace didpix::tensor;
using Clock = std::chrono::steady_clock;

void require(bool valid) {
    if (!valid) {
        throw std::runtime_error("Incorrect tensor result or invalid fixture");
    }
}

template <class F>
void measure(const char *name, F work) {
    const auto start = Clock::now();
    work();
    const auto elapsed = Clock::now() - start;
    std::cout << name << ','
              << std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count() << '\n';
}

template <class T>
Writable buffer(std::vector<T> &data, DType type) {
    return Writable(std::as_writable_bytes(std::span(data)), type, Layout({data.size()}));
}

void copies() {
    std::vector<std::uint8_t> a(100010000), b(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        a[i] = static_cast<std::uint8_t>(i);
    }
    const auto x = buffer(a, DType::u8).read();
    const auto y = buffer(b, DType::u8);
    std::stop_source cancel;
    for (const auto &stop : {std::stop_token{}, cancel.get_token()}) {
        std::ranges::fill(b, 173);
        measure(stop.stop_possible() ? "cancellable" : "copy", [&] { copy(x, y, stop); });
        require(a == b);
    }
}

void diagnostics() {
    constexpr std::size_t n = 16780000;
    std::vector<std::uint8_t> a(n), b(n);
    std::uint64_t sum = 0, squares = 0;
    for (std::size_t i = 0; i < n; ++i) {
        a[i] = b[i] = static_cast<std::uint8_t>(i);
        sum += a[i];
        squares += a[i] * a[i];
    }
    const auto x = buffer(a, DType::u8).read();
    const auto y = buffer(b, DType::u8).read();
    const auto sample = [&](const char *name, std::optional<std::size_t> first, std::size_t count) {
        Difference d;
        measure(name, [&] { d = compare(x, y); });
        require(d.count == n && d.first == first && d.mismatches == count && d.finite_pairs == n &&
                d.max_abs == (count ? 1 : 0) &&
                std::abs(d.mean_abs - static_cast<long double>(count) / n) < 1.e-14L);
    };
    sample("equal", {}, 0);
    const auto single = [&](const char *name, std::size_t index) {
        b[index] ^= 1;
        sample(name, index, 1);
        b[index] ^= 1;
    };
    single("first", 0);
    single("middle", n / 2);
    single("late", n - 7);
    for (auto &v : b) {
        v ^= 1;
    }
    sample("dense", 0, n);
    Stats s;
    measure("stats", [&] { s = stats(x); });
    const long double mean = static_cast<long double>(sum) / n;
    const long double variance = static_cast<long double>(squares) / n - mean * mean;
    require(s.finite == n && s.minimum == 0 && s.maximum == 255 && s.mean && s.stddev &&
            std::abs(*s.mean - mean) < 1.e-9L &&
            std::abs(*s.stddev - std::sqrt(variance)) < 1.e-9L);
}

void affine(const char *path) {
    constexpr std::size_t n = 16777219;
    std::vector<float> a(n), decoded(n);
    std::vector<std::int8_t> codes(n);
    std::ifstream file(path, std::ios::binary);
    require(bool(file.read(reinterpret_cast<char *>(a.data()), n * sizeof(float))));
    const auto input = buffer(a, DType::f32).read();
    const auto out = buffer(codes, DType::i8);
    const auto restored = buffer(decoded, DType::f32);
    const double scales[]{0.01};
    const Quant params{scales};
    measure("encode", [&] { quantize(input, out, params); });
    const auto encoded = out.read();
    measure("decode", [&] { dequantize(encoded, restored, params); });
    for (std::size_t i = 0; i < n; ++i) {
        const auto expected = std::clamp(std::nearbyint(a[i] / scales[0]), -128., 127.);
        require(codes[i] == expected && decoded[i] == static_cast<float>(expected * scales[0]));
    }
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Supply the float32 fixture path\n";
        return 2;
    }
    copies();
    diagnostics();
    affine(argv[1]);
}
