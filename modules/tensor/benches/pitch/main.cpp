#include <didpix/tensor/copy.hpp>
#include <algorithm>
#include <chrono>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
using namespace didpix::tensor;
using Clock = std::chrono::steady_clock;

template <class F>
auto elapsed(F work) {
    const auto start = Clock::now();
    work();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - start).count();
}

void measure(std::size_t rows, std::size_t cols) {
    const auto width = cols * 3, pitch = width + 64;
    std::vector<std::byte> src(rows * pitch), dst(rows * width);
    for (std::size_t i = 0; i < src.size(); ++i) {
        src[i] = std::byte(i % 251);
    }
    const View a(src, DType::u8,
                 Layout({rows, cols, 3}, {static_cast<std::ptrdiff_t>(pitch), 3, 1}));
    const Writable b(dst, DType::u8, Layout({rows, cols, 3}));
    // Both paths start with identical addresses and a poisoned destination.
    auto sample = [&](bool direct) {
        std::ranges::fill(dst, std::byte{255});
        const auto ns = elapsed([&] {
            if (direct) {
                for (std::size_t y = 0; y < rows; ++y) {
                    std::memcpy(dst.data() + y * width, src.data() + y * pitch, width);
                }
            } else {
                copy(a, b);
            }
        });
        for (std::size_t y = 0; y < rows; ++y) {
            if (std::memcmp(dst.data() + y * width, src.data() + y * pitch, width) != 0) {
                throw std::runtime_error("Incorrect packed row");
            }
        }
        return ns;
    };
    sample(true);
    sample(false);
    for (int i = 0; i < 48; ++i) {
        const auto first = sample(i % 2 == 0);
        const auto second = sample(i % 2 != 0);
        std::size_t seen = 0;
        const auto walk = elapsed([&] {
            blocks(a, b, [&](Block v) {
                if (v.a != seen * pitch || v.b != seen * width || v.count != width || v.da != 1 ||
                    v.db != 1) {
                    throw std::runtime_error("Unexpected row traversal");
                }
                ++seen;
            });
        });
        if (seen != rows) {
            throw std::runtime_error("Missing row");
        }
        std::cout << rows << ',' << i << ',' << (i % 2 ? first : second) << ','
                  << (i % 2 ? second : first) << ',' << walk << '\n';
    }
}
} // namespace

int main() {
    std::cout << "height,pair,didpix_ns,memcpy_ns,walk_ns\n";
    measure(1080, 1920);
    measure(2160, 3840);
}
