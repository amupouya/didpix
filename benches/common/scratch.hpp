#pragma once

#include <filesystem>
#include <fstream>
#include <random>
#include <span>

namespace didpix::bench {
/// Reserve a fresh directory, even when two benchmarks start together.
class Scratch {
public:
    Scratch()
        : directory_(std::filesystem::temp_directory_path() /
                     ("didpix-" + std::to_string(std::random_device{}()))),
          path_(directory_ / "payload") {
        if (!std::filesystem::create_directory(directory_)) {
            throw std::runtime_error("Cannot reserve scratch directory");
        }
    }

    Scratch(const Scratch &) = delete;
    Scratch &operator=(const Scratch &) = delete;

    ~Scratch() {
        std::error_code ec;
        std::filesystem::remove(path_, ec);
        std::filesystem::remove(directory_, ec);
    }

    void write(std::span<const std::byte> bytes) const {
        std::ofstream out;
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out.open(path_, std::ios::binary);
        out.write(reinterpret_cast<const char *>(bytes.data()), std::streamsize(bytes.size()));
        out.close();
    }

    [[nodiscard]] const std::filesystem::path &path() const noexcept { return path_; }

private:
    std::filesystem::path directory_, path_;
};
} // namespace didpix::bench
