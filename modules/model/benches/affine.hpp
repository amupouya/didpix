#pragma once

#include "onnx_fixture.hpp"
#include <didpix/model/backend.hpp>
#include <array>
#include <cstring>
#include <stdexcept>

namespace didpix::model::fixture {

inline Artifact affine() {
    return Artifact(io::Reader(io::File(bench::onnx_path("affine.onnx"))));
}

inline const Properties roles{{"positive", "raw"}, {"y", "raw"}};

inline Backend backend(bool gpu) {
    auto provider = gpu ? onnx_cuda({.arena_bytes = 128u << 20}) : onnx_cpu();
    if (!provider) {
        throw std::runtime_error("Requested ONNX Runtime provider unavailable");
    }
    return std::move(*provider);
}

// x[i] = [i%64, 3]. Multiply by [2,-1] and add [1,1].
struct Rows {
    explicit Rows(unsigned n) : data(2 * n, 3) {
        for (unsigned i = 0; i < n; ++i) {
            data[2 * i] = float(i % 64);
        }
    }

    tensor::View x() const {
        return {std::as_bytes(std::span(data)), tensor::DType::f32,
                tensor::Layout({data.size() / 2, 2})};
    }

    tensor::View bias() const {
        return {std::as_bytes(std::span(offset)), tensor::DType::f32, tensor::Layout({2})};
    }

    std::vector<float> data;
    std::array<float, 2> offset{1, 1};
};

inline bool check(std::span<const std::byte> bytes, size_t start, size_t rows) {
    if (!rows || bytes.size() != 8 * rows) {
        return false;
    }
    for (const auto i : {size_t{0}, rows - 1}) {
        std::array<float, 2> pair{};
        std::memcpy(pair.data(), bytes.data() + 8 * i, 8);
        if (pair[0] != float(2 * ((start + i) % 64) + 1) || pair[1] != -2) {
            return false;
        }
    }
    return true;
}
} // namespace didpix::model::fixture
