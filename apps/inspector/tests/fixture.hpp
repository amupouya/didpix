#pragma once

#include <didpix/model/meta.hpp>

namespace didpix::apps::inspector::test {

/// Use the tracked model suite directly. No generated model or download.
inline io::Reader reader(const char *name = "affine.onnx") {
    const auto root =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path();
    return io::Reader(io::File(root / "modules/model/tests/models" / name));
}
} // namespace didpix::apps::inspector::test
