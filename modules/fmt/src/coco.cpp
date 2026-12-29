#include "coco.hpp"

namespace didpix::fmt::coco {

namespace {

// Dataset tasks and prediction tasks use different COCO wire names.
std::string_view task_name(Task task) {
    switch (task) {
    case Task::instances:
        return "instances";
    case Task::keypoints:
        return "keypoints";
    case Task::panoptic:
        return "panoptic";
    case Task::boxes:
        return "bbox";
    case Task::masks:
        return "segmentation";
    case Task::poses:
        return "keypoint";
    }
    throw std::invalid_argument("Unknown COCO profile");
}

} // namespace

Invalid::Invalid(Fault reason, std::string path, ResourceKey resource, uint64_t position,
                 std::optional<Id> id)
    : std::invalid_argument("Invalid COCO field " + path + " at byte " + std::to_string(position)),
      fault(reason), field(std::move(path)), source(resource), offset(position), entity(id) {}

Profile profile(Task task) {
    const bool prediction = detail::results(task);
    const auto version = task == Task::panoptic ? "2018" : "2017";
    const auto dialect = prediction ? "results" : "dataset";

    Profile result{{"coco", version, dialect, "image", std::string(task_name(task))},
                   "pixels",
                   "xywh, image edges"};

    // All operations share the same identity fields and external input requirements.
    for (auto &support : result.operations) {
        support.status = Status::partial;
        support.reason =
            "Explicit JSON profile. Sidecars require caller-supplied pixels and references.";
        support.reference = "COCO native examples in tests/coco.cpp";
        support.fields = {"image_id", "category_id"};

        if (prediction) {
            support.required = {"catalog"};
            support.fields.push_back("score");
        } else if (task == Task::panoptic) {
            support.required = {"RGB rows"};
        }
    }
    return result;
}

} // namespace didpix::fmt::coco
