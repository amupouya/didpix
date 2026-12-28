#pragma once

#include <functional>
#include <span>
#include <stdexcept>

namespace didpix::geo::detail {

template <class In, class Out> void disjoint(std::span<const In> input, std::span<Out> output) {
    if (input.empty() || output.empty())
        return;
    // std::less orders pointers even across unrelated allocations. Strict
    // comparisons let adjacent half-open ranges share an endpoint.
    const std::less<const void *> before;
    if (before(input.data(), output.data() + output.size()) &&
        before(output.data(), input.data() + input.size()))
        throw std::invalid_argument("Input and output overlap");
}

template <class In, class Out> void check_batch(std::span<const In> input, std::span<Out> output) {
    if (input.size() != output.size())
        throw std::invalid_argument("Mismatched batch sizes");
    disjoint(input, output);
}

} // namespace didpix::geo::detail
