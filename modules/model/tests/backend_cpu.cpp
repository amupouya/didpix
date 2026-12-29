#include <didpix/model/backend.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
TEST(CpuOnly, CudaSelectionIsUnavailableWithoutAProvider) {
    EXPECT_FALSE(onnx_cuda().has_value());
}
} // namespace didpix::model
