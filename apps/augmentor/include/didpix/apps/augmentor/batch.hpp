#pragma once

/// @file
/// @brief Stream bounded source and variation pairs with original and derived evidence.

#include <didpix/apps/augmentor/policy.hpp>

namespace didpix::apps::augmentor {

struct Input {
    Original original;
    std::span<const pipe::Label> labels = {};
    const ann::Skeleton *skeleton = nullptr;
};

/// The sink may retain Sample, Evidence and Assessment by value. Pixel
/// views expire at callback return. The original always remains host-owned.
struct Variation {
    size_t index;
    const Input &input;
    const Replay &replay;
    const Image &image;
    const Evidence &evidence;
    const Assessment &assessment;
};

struct Budget {
    size_t variations = 4096, workspace = 1u << 30, events = 1u << 20;
    pipe::LabelLimits labels = {};
};

/// Visit sources in order, then each requested seed for that source.
/// A failed transform, callback or cancellation stops the batch immediately.
void batch(const Recipe &recipe, std::span<const Input> inputs, std::span<const Seed> seeds,
           ann::SchemaVersion schema, const ann::Policy &policy,
           const std::function<void(const Variation &)> &receive, Budget budget = {});

} // namespace didpix::apps::augmentor
