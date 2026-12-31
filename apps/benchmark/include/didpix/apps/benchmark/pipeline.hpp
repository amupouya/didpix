#pragma once
/// @file Media decoding and presentation remain optional, explicit host boundaries.
#include <didpix/apps/benchmark/run.hpp>
#include <didpix/predict/run.hpp>

namespace didpix::apps::benchmark {
using Decode = std::function<predict::Request(const Sample &)>;
using Render = std::function<void(std::span<const predict::Prediction>)>;
/// Decode each encoded input once. Views returned by the host must last through prediction.
[[nodiscard]] predict::Execution pipeline(const predict::Worker &, Call, const Decode &,
                                          predict::Budget budget = {}, const Render &render = {});
/// Prepared views exclude media decoding from the timed workflow.
[[nodiscard]] predict::Execution pipeline(const predict::Worker &, Call,
                                          std::span<const predict::Request>,
                                          predict::Budget budget = {}, const Render &render = {});
} // namespace didpix::apps::benchmark
