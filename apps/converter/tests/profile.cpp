#include <didpix/apps/converter/profile.hpp>
#include <gtest/gtest.h>
#include <didpix/fmt/coco.hpp>
#include <didpix/fmt/yolo.hpp>
#include <didpix/fmt/kitti.hpp>

namespace didpix::apps::converter {

TEST(ConverterProfile, OnlyExactTaskAndDialectEnableTheRoute) {
    auto catalog = profiles();
    auto source = fmt::coco::profile(fmt::coco::Task::instances).key;
    auto target = fmt::yolo::profile(fmt::yolo::Task::detect).key;
    EXPECT_EQ(route(catalog, source, target), Route::coco_to_yolo);
    EXPECT_EQ(route(catalog, target, source), Route::adapters_only);
    EXPECT_EQ(route(catalog, source, fmt::kitti::profile(fmt::kitti::Mode::tracking).key),
              Route::adapters_only);
    target.dialect = "trailing-score";
    EXPECT_EQ(route(catalog, source, target), Route::adapters_only);
    target.version = "unknown";
    EXPECT_EQ(route(catalog, source, target), Route::unavailable);
}

TEST(ConverterProfile, OperationAndAvailabilityAreIndependent) {
    auto from = fmt::coco::profile(fmt::coco::Task::instances);
    auto to = fmt::yolo::profile(fmt::yolo::Task::detect);
    auto check = [&] { return route(fmt::Profiles({from, to}), from.key, to.key); };
    to.available = false;
    EXPECT_EQ(check(), Route::unavailable);
    to.available = true;
    to.operations[size_t(fmt::Operation::read)].status = fmt::Status::untested;
    EXPECT_EQ(check(), Route::unavailable);
    to.operations[size_t(fmt::Operation::read)].status = fmt::Status::partial;
    to.operations[size_t(fmt::Operation::write)].status = fmt::Status::unsupported;
    EXPECT_EQ(check(), Route::unavailable);
    EXPECT_THROW((void)profiles({from}), std::invalid_argument);
}
} // namespace didpix::apps::converter
