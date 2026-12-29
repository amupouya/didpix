#pragma once

/// @file
/// @brief Landmarks, oriented volumes and confidence-aware depth in source frames.

#include <didpix/predict/classify.hpp>
#include <didpix/pipe/map.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/scene/depth.hpp>

namespace didpix::predict {
/// Missing coordinates retain their landmark IDs and original scores.
template <class Point>
struct Landmark {
    ann::LandmarkId id;
    std::optional<Point> point;
    double confidence;
};

/// Rows follow the declared skeleton order. Last field is confidence.
/// Input coordinates use continuous image edges or physical XYZ.
[[nodiscard]] std::vector<Landmark<geo::Point2>>
joints(Matrix xy_score, const ann::Skeleton &skeleton, const pipe::Path &path, double threshold);
[[nodiscard]] std::vector<Landmark<geo::Point3>>
joints(Matrix xyz_score, const ann::Skeleton &skeleton, const geo::Pose &pose, double threshold);
enum class Anchor { center, lower_z };

struct Volume {
    size_t row;
    geo::Frame frame;
    geo::Cuboid box;
    Score score;
};

/// XYZ, full lengths, yaw in radians or scalar-first quaternion, final
/// probability and channel. Lower Z is measured on the local box axis.
[[nodiscard]] std::vector<Volume> volumes(Matrix rows, const Classes &classes,
                                          const geo::Pose &pose, Anchor anchor,
                                          size_t limit = 1u << 20, std::stop_token stop = {});
/// Filter a prediction window without inventing metric scale. If a confidence
/// gate is requested every valid reading must have confidence evidence.
void depth(const scene::Depth &source, mask::Window window, std::span<scene::Reading> output,
           std::optional<double> min_confidence = {}, std::stop_token stop = {});
} // namespace didpix::predict
