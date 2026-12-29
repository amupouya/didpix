#pragma once
#include <didpix/model/graph.hpp>
#include <onnx.pb.h>

namespace didpix::model::detail {
using Proto = onnx::TensorProto;
std::optional<tensor::DType> dtype(int type);
Weight weight(const Proto &data, std::vector<External> &manifest, size_t &budget);
} // namespace didpix::model::detail
