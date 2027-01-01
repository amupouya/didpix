#pragma once
/// @file Private comparison client. Fixture preparation and validation stay outside timing.
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace comparison {
using Path = std::filesystem::path;

template <class T>
std::vector<T> load(const Path &path) {
    const auto bytes = std::filesystem::file_size(path);
    if (!bytes || bytes % sizeof(T)) {
        throw std::invalid_argument("Invalid fixture size");
    }
    std::vector<T> values(bytes / sizeof(T));
    std::ifstream in(path, std::ios::binary);
    if (!in.read(reinterpret_cast<char *>(values.data()), bytes)) {
        throw std::runtime_error("Short fixture");
    }
    return values;
}

template <class T>
auto bytes_of(const T &v) {
    if constexpr (requires { v.read().flat(); }) {
        return v.read().flat();
    } else {
        return std::as_bytes(std::span(v));
    }
}

// Run one warmup and one operation per request. Export the full result
// outside the clock so the parent can compare every element in every round.
template <class F>
void serve(const Path &output, F compute) {
    using Clock = std::chrono::steady_clock;
    for (char request; std::cin >> request;) {
        if (request != 'r') {
            throw std::invalid_argument("Invalid measurement request");
        }
        const auto start = Clock::now();
        decltype(auto) values = compute();
        const auto elapsed = Clock::now() - start;
        auto bytes = bytes_of(values);
        std::ofstream file(output, std::ios::binary);
        file.exceptions(std::ios::badbit | std::ios::failbit);
        file.write(reinterpret_cast<const char *>(bytes.data()), bytes.size());
        file.close();
        std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count()
                  << std::endl;
    }
}

void direct_flip(const Path &input, const Path &output);
void arrays(std::string_view task, const Path &input, const Path &output);
void images(std::string_view task, const Path &input, const Path &output);
void catalog(std::string_view task, const Path &input, const Path &output);
} // namespace comparison
