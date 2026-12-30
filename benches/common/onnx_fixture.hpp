#pragma once
#include <cstdlib>
#include <filesystem>
#include <string>

namespace didpix::bench {
inline std::filesystem::path onnx_path(const char *file) {
    return std::filesystem::path(__FILE__).parent_path().parent_path().parent_path() /
           "modules/model/tests/models" / file;
}

/// Use the ONNX backend test graph when available. The tracked affine model
/// keeps selective builds independent of Python and downloads.
struct OnnxFixture {
    const char *large = std::getenv("DIDPIX_BENCH_DENSENET");

    std::filesystem::path path() const {
        if (large) {
            return large;
        }
        return onnx_path("affine.onnx");
    }

    unsigned nodes() const { return large ? 1746 : 3; }

    unsigned elements() const { return large ? 1967 : 2; }

    unsigned operators() const { return large ? 11 : 3; }

    std::string digest() const {
        return large ? "49ddb5712797d6164f1d864bedaad927de4f3909ad1b4ba390a92c2f8150e9f6"
                     : "488c02e6aee408f557902a4763846dd782e3c7a985aecd340e2120a0a392bb0e";
    }
};
} // namespace didpix::bench
