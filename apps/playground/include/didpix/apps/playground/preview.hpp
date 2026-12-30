#pragma once

/// @file
/// @brief Choose exact neighborhood support or explicit approximate previews.

#include <didpix/apps/playground/run.hpp>

namespace didpix::apps::playground {

/// A preview has no full-resolution delivery interface, even when its support
/// covers the whole image. The visible tensor can have noncompact strides.
class Preview {
public:
    Preview(const Recipe &recipe, Original original, pipe::Rect requested, bool approximate = false,
            size_t max_bytes = 1u << 30, std::stop_token stop = {});

    [[nodiscard]] pipe::Preview region() const noexcept { return region_; }

    [[nodiscard]] Spec input() const noexcept { return input_; }

    [[nodiscard]] Spec full() const noexcept { return full_; }

    [[nodiscard]] data::Ref source() const noexcept { return tile_.source(); }

    [[nodiscard]] const Recipe &recipe() const & noexcept { return tile_.recipe(); }

    const Recipe &recipe() const && = delete;
    [[nodiscard]] tensor::View view() const &;
    tensor::View view() const && = delete;

private:
    pipe::Preview region_;
    Spec input_, full_;
    Result tile_;
};

/// Borrow a logical output rectangle from an image or packed tensor.
[[nodiscard]] tensor::View region(const Result &result, pipe::Rect rect);
tensor::View region(Result &&, pipe::Rect) = delete;

} // namespace didpix::apps::playground
