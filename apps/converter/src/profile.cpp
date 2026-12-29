#include <didpix/apps/converter/profile.hpp>
#include <didpix/fmt/coco.hpp>
#include <didpix/fmt/yolo.hpp>
#include <didpix/fmt/voc.hpp>
#include <didpix/fmt/cvat.hpp>
#include <didpix/fmt/oid.hpp>
#include <didpix/fmt/labelme.hpp>
#include <didpix/fmt/openlabel.hpp>
#include <didpix/fmt/kitti.hpp>
#include <didpix/fmt/nus.hpp>

namespace didpix::apps::converter {

fmt::Profiles profiles(std::vector<fmt::Profile> entries) {
    namespace y = fmt::yolo;
    namespace v = fmt::voc;
    using Coco = fmt::coco::Task;
    using Oid = fmt::oid::Kind;
    for (auto task : {Coco::instances, Coco::keypoints, Coco::panoptic, Coco::boxes, Coco::masks,
                      Coco::poses}) {
        entries.push_back(fmt::coco::profile(task));
    }
    for (auto task : {y::Task::detect, y::Task::segment, y::Task::pose, y::Task::obb}) {
        entries.push_back(y::profile(task));
        entries.push_back(y::profile(task, true));
    }
    entries.push_back(y::profile(y::Task::classify));
    for (auto convention : {v::Convention::one_inclusive, v::Convention::zero_inclusive,
                            v::Convention::zero_half_open}) {
        for (auto year : {v::Year::voc2007, v::Year::voc2012}) {
            entries.push_back(v::profile({year, v::Task::detection, convention}));
            entries.push_back(v::profile({year, v::Task::classification, convention}));
        }
        entries.push_back(v::profile({v::Year::voc2012, v::Task::segmentation, convention}));
    }
    for (auto kind : {Oid::images, Oid::classes, Oid::labels, Oid::boxes, Oid::relations,
                      Oid::masks, Oid::points}) {
        entries.push_back(fmt::oid::profile(kind));
    }
    entries.push_back(fmt::labelme::profile());
    entries.push_back(fmt::cvat::profile(fmt::cvat::Mode::image));
    entries.push_back(fmt::cvat::profile(fmt::cvat::Mode::video));
    entries.push_back(fmt::kitti::profile(fmt::kitti::Mode::object));
    entries.push_back(fmt::kitti::profile(fmt::kitti::Mode::tracking));
    for (bool lidar : {false, true}) {
        for (bool panoptic : {false, true}) {
            entries.push_back(fmt::nus::profile({lidar, panoptic}));
        }
    }
    entries.push_back(fmt::openlabel::profile());
    return fmt::Profiles(std::move(entries));
}

Route route(const fmt::Profiles &catalog, const fmt::ProfileKey &source,
            const fmt::ProfileKey &target) {
    const auto supports = [](const fmt::Profile *p, fmt::Operation op) {
        if (!p || !p->available) {
            return false;
        }
        auto status = p->describe(op).status;
        return status == fmt::Status::verified || status == fmt::Status::partial;
    };
    auto dest = catalog.find(target);
    if (!supports(catalog.find(source), fmt::Operation::read) ||
        !supports(dest, fmt::Operation::write) || !supports(dest, fmt::Operation::read)) {
        return Route::unavailable;
    }
    static const auto from = fmt::coco::profile(fmt::coco::Task::instances).key;
    static const auto to = fmt::yolo::profile(fmt::yolo::Task::detect).key;
    return source == from && target == to ? Route::coco_to_yolo : Route::adapters_only;
}
} // namespace didpix::apps::converter
