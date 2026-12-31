#pragma once
/// @file
/// @brief Local execution on borrowed sessions with pinned task profiles.
#include <didpix/apps/autolabel/run.hpp>

#include <didpix/predict/local.hpp>
#include <didpix/predict/sam.hpp>
#include <didpix/predict/run.hpp>

namespace didpix::apps::autolabel {

/// The borrowed worker must outlive the adapter. One exclusive adapter per execution slot.
class Detector {
public:
    Detector(ProfileRef, const predict::Worker &);
    [[nodiscard]] predict::Execution run(std::span<const Ticket>, std::span<const predict::Request>,
                                         const Live &, std::stop_token stop = {}) const;

    [[nodiscard]] const predict::Worker &worker() const { return worker_; }

    [[nodiscard]] ProfileRef profile() const { return profile_; }

    [[nodiscard]] predict::Budget budget() const;

private:
    ProfileRef profile_;
    const predict::Worker &worker_;
};

struct Classification {
    predict::Pixels pixels;
    std::optional<predict::Vocabulary> terms = {};
    size_t top = 1;
};

struct Elements {
    tensor::View rows;
    std::span<const uint64_t> ids;
    size_t top = 1;
};

struct Planes {
    predict::Pixels pixels;
    predict::Cut cut;
};

struct Voxels {
    tensor::View grid;
    predict::Cut cut;
};

struct Pose2 {
    predict::Pixels pixels;
    const ann::Skeleton &skeleton;
    const pipe::Path &path;
    double threshold;
};

struct Pose3 {
    tensor::View rows;
    const ann::Skeleton &skeleton;
    const geo::Pose &pose;
    double threshold;
};

struct Cuboids {
    tensor::View rows;
    const geo::Pose &pose;
    predict::Anchor anchor;
};

struct Refine {
    const predict::Local &encoder;
    Features &features;
    const Prompts &prompts;
    std::string support;
    /// Read pixels lazily on an encoder miss. The host keeps their owner alive through run().
    std::function<predict::Pixels()> read;
    predict::Cut cut;
};

/// Original RGB image read once per source revision. Each request carries the entire click history.
struct SamRefine {
    const predict::Sam &model;
    Features &features;
    const Prompts &prompts;
    std::function<img::View()> read;
    predict::Cut cut{predict::Activation::sigmoid, .5};
};

using Input = std::variant<Classification, Elements, Planes, Voxels, Pose2, Pose3, Cuboids, Refine>;
using Output =
    std::variant<std::vector<predict::Label>, std::vector<mask::Runs>, mask::Runs,
                 std::vector<predict::Landmark<geo::Point2>>,
                 std::vector<predict::Landmark<geo::Point3>>, std::vector<predict::Volume>>;

/// A prepared interpretation for a typed model. Only classification accepts multiple sources.
class Local {
public:
    Local(ProfileRef, const predict::Local &);
    /// Sparse, variable-length clicks bypass the dense guidance adapter.
    [[nodiscard]] static mask::Runs refine(const Ticket &, const SamRefine &, const Live &,
                                           std::stop_token stop = {});
    [[nodiscard]] Output run(std::span<const Ticket>, const Input &, const Live &,
                             std::stop_token stop = {}) const;

private:
    ProfileRef profile_;
    const predict::Local &runner_;
};

} // namespace didpix::apps::autolabel
