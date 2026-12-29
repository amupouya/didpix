#include "coco.hpp"
namespace didpix::fmt::coco {
Invalid::Invalid(Fault f, std::string path, ResourceKey src, uint64_t pos, std::optional<Id> id)
    : std::invalid_argument("Invalid COCO field " + path + " at byte " + std::to_string(pos)),
      fault(f), field(std::move(path)), source(src), offset(pos), entity(id) {}
Profile profile(Task task) {
    constexpr std::array names = {"instances", "keypoints",    "panoptic",
                                  "bbox",      "segmentation", "keypoint"};
    if (task < Task::instances || task > Task::poses) {
        throw std::invalid_argument("Unknown COCO profile");
    }
    Profile p{{"coco", task == Task::panoptic ? "2018" : "2017",
               detail::results(task) ? "results" : "dataset", "image", names[size_t(task)]},
              "pixels",
              "xywh, image edges"};
    for (auto &o : p.operations) {
        o = {Status::partial,
             "Explicit JSON profile. Sidecars require caller-supplied pixels and references.",
             "COCO native examples in tests/coco.cpp",
             {"image_id", "category_id"},
             {}};
        if (detail::results(task)) {
            o.required = {"catalog"};
            o.fields.push_back("score");
        }
        if (task == Task::panoptic) {
            o.required = {"RGB rows"};
            o.fields.push_back("segments_info");
        }
    }
    return p;
}
} // namespace didpix::fmt::coco
