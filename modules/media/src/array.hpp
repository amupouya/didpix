#pragma once

#include <didpix/media/array.hpp>
#include <functional>

namespace didpix::media::detail {

// A sequential decoder supplies exactly the requested bytes or throws.
// The NPY parser owns shape checks and allocates the destination once.
using ReadExact = std::function<void(std::span<std::byte>)>;
tensor::Tensor stream_npy(size_t size, const ReadExact &read, const Limits &limits);

} // namespace didpix::media::detail
